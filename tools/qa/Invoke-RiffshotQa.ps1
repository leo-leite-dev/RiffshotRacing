[CmdletBinding()]
param(
    [ValidateSet('Offline', 'Runtime')]
    [string] $Mode = 'Offline',
    [string] $RuntimeSource,
    [string] $PresentMonPath,
    [string] $ScenarioPlan,
    [string] $SandboxRoot,
    [string] $ReportDirectory,
    [int] $DurationSeconds = 60,
    [int] $SamplesPerResolution = 3,
    [switch] $AllowGameLaunch,
    [switch] $KeepSandbox
)

$ErrorActionPreference = 'Stop'
Import-Module (Join-Path $PSScriptRoot 'RiffshotQa.psm1') -Force
$runtimeSourceWasExplicit = $PSBoundParameters.ContainsKey('RuntimeSource')
if (-not $RuntimeSource) { $RuntimeSource = Join-Path $PSScriptRoot '..\..\bin\Release' }
if (-not $SandboxRoot) { $SandboxRoot = Join-Path $env:LOCALAPPDATA 'Temp\opencode\riffshot-qa' }
if (-not $ReportDirectory) { $ReportDirectory = Join-Path $SandboxRoot 'reports' }
$results = [System.Collections.Generic.List[object]]::new()
$runId = [DateTime]::UtcNow.ToString('yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N').Substring(0, 8)
$reportPath = Join-Path $ReportDirectory "$runId.json"
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
$preflightState = @{
    Plan = $null; PresentMon = $null; Runtime = $null; StartupCapability = $null
    StartupMode = $null; DependencyManifest = $null; DependencyAudit = $null
    ExternalAssetRoot = $null
}
$offlineDependencyState = @{ Audit = $null; AssetRoot = $null; Manifest = $null }
[void][IO.Directory]::CreateDirectory([IO.Path]::GetFullPath($ReportDirectory))

function Invoke-RiffshotQaRunResolution {
    param(
        [int] $Width,
        [int] $Height,
        [object] $Plan,
        [string] $RuntimePath,
        [string] $PresentMon,
        [string] $SandboxParent,
        [string] $Artifacts,
        [int] $Seconds,
        [int] $SampleCount,
        [bool] $PreserveSandbox,
        [object] $DependencyAudit,
        [System.Collections.Generic.List[object]] $Results
    )

    $label = if ($Width -eq 1920) { 'fhd' } else { 'qhd' }
    $runState = @{ Sandbox = $null; GameProcess = $null; ReadyWindow = $null; SmokePassed = $false; RaceStarted = $false }
    $sandboxName = "$runId-$label"
    try {
        [void](Invoke-RiffshotQaCase -Name "$label sandbox/configuração" -Results $Results -Action {
            $runState.Sandbox = New-RiffshotQaSandbox -RuntimeSource $RuntimePath `
                -ExternalAssetRoot $preflightState.ExternalAssetRoot `
                -ExternalAssetFiles @($DependencyAudit.ExternalAssetFiles) `
                -ExternalAssetRuntimeLookupPrefix $DependencyAudit.ExternalAssetRuntimeLookupPrefix `
                -RedundantDataFilePaths @($DependencyAudit.VerifiedRedundantDataFiles | ForEach-Object { $_.Path }) `
                -SandboxRoot $SandboxParent -Name $sandboxName
            $actual = Set-RiffshotQaResolution -UserXmlPath (Join-Path $runState.Sandbox.Path 'user.xml') -Width $Width -Height $Height
            if ($actual -ne "$Width $Height") { throw "Resolução não aplicada ao sandbox: $actual" }
            return [pscustomobject]@{
                SandboxRoot = $runState.Sandbox.Root
                RuntimeDirectory = $runState.Sandbox.Path
                Resolution = $actual
                ExternalAssetCount = $runState.Sandbox.ExternalAssetCount
                RuntimeAssetPath = $runState.Sandbox.AssetPath
                RedundantDataFileCountOmitted = $runState.Sandbox.RedundantDataFileCountOmitted
            }
        })
        if (-not $runState.Sandbox) {
            $Results.Add([pscustomobject]@{
                Name = "$label smoke test de inicialização"
                Status = 'BLOCKED'
                StartedUtc = [DateTime]::UtcNow.ToString('o')
                DurationMs = 0
                Message = 'Sandbox/configuração falhou; smoke test não foi iniciado.'
                Data = $null
            })
            Add-RiffshotQaBlockedDependents -Label $label -SampleCount $SampleCount `
                -Reason 'Sandbox/configuração falhou; testes dependentes não foram executados.' `
                -BlockedBy "$label sandbox/configuração" `
                -Results $Results
            return
        }

        $smokePassed = Invoke-RiffshotQaCase -Name "$label smoke test de inicialização" -Results $Results -Action {
            $mainMenuAsset = [IO.Path]::GetFullPath((Join-Path $runState.Sandbox.Path `
                (Join-Path $DependencyAudit.ExternalAssetRuntimeLookupPrefix `
                    'ui\main-menu-rock-neon.png')))
            if (-not (Test-Path -LiteralPath $mainMenuAsset -PathType Leaf)) {
                throw "Smoke de inicialização falhou por dependência compartilhada ausente: '$mainMenuAsset' (WorkingDirectory='$($runState.Sandbox.Path)')."
            }
            $runState.GameProcess = Start-Process -FilePath $runState.Sandbox.Executable `
                -WorkingDirectory $runState.Sandbox.Path -PassThru
            $runState.ReadyWindow = Wait-RiffshotWindowReady -Process $runState.GameProcess `
                -TimeoutSeconds ([int]$Plan.windowTimeoutSeconds) `
                -ExpectedExecutablePath $runState.Sandbox.Executable
            $smoke = Wait-RiffshotQaInitializationSmoke -Process $runState.GameProcess `
                -WorkingDirectory $runState.Sandbox.Path `
                -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt') `
                -ExpectedMainMenuAsset $mainMenuAsset -ExpectedWidth $Width -ExpectedHeight $Height `
                -TimeoutSeconds ([int]$Plan.windowTimeoutSeconds)
            $runState.SmokePassed = $true
            return [pscustomobject]@{
                ProcessId = $runState.GameProcess.Id
                Executable = $runState.ReadyWindow.ExecutablePath
                WorkingDirectory = $smoke.WorkingDirectory
                MainMenuAssetPath = $smoke.MainMenuAssetPath
                InitializationMarkerObserved = $smoke.InitializationMarkerObserved
                StableMilliseconds = $smoke.StableMilliseconds
                Window = $smoke.Window
            }
        } -FailureContext {
            param($failure)
            $logPath = Join-Path $runState.Sandbox.Path 'appLog.txt'
            $logText = if (Test-Path -LiteralPath $logPath -PathType Leaf) {
                (Read-RiffshotQaAppLog -LogPath $logPath)
            } else { '' }
            $logStatus = Get-RiffshotQaStartupLogStatus -LogText $logText
            $processDiagnostics = if ($runState.GameProcess) {
                Get-RiffshotQaProcessWindowDiagnostics -ProcessId $runState.GameProcess.Id `
                    -ExpectedExecutablePath $runState.Sandbox.Executable -SandboxPath $runState.Sandbox.Path
            } else { $null }
            [pscustomobject]@{
                SharedDependencyFailure = $logStatus.SharedDependencyFailure -or
                    $failure.Exception.Message -match 'dependência compartilhada'
                MissingDependencyPath = if ($logStatus.MissingDependencyPath) {
                    $logStatus.MissingDependencyPath
                } elseif ($failure.Exception.Message -match "dependência compartilhada ausente: '([^']+)'") {
                    $Matches[1]
                } else { $null }
                InitializationMarkerObserved = $logStatus.InitializationMarkerObserved
                ProcessDiagnostics = $processDiagnostics
            }
        }

        if (-not $smokePassed) {
            $smokeData = $Results[$Results.Count - 1].Data
            $reason = if ($smokeData.SharedDependencyFailure) {
                "Smoke de inicialização falhou por dependência compartilhada '$($smokeData.MissingDependencyPath)'; navegação, benchmarks e perfil bloqueados."
            } else {
                "Smoke de inicialização falhou: $($Results[$Results.Count - 1].Message)"
            }
            Add-RiffshotQaBlockedDependents -Label $label -SampleCount $SampleCount `
                -Reason $reason -Results $Results
            return
        }

        $racePassed = Invoke-RiffshotQaCase -Name "$label navegação/corrida" -Results $Results -Action {
            $focusResult = Set-RiffshotQaForeground -ProcessId $runState.GameProcess.Id `
                -ExpectedExecutablePath $runState.Sandbox.Executable `
                -ReadinessTimeoutSeconds ([int]$Plan.windowTimeoutSeconds)
            Invoke-RiffshotQaPlanSteps -ProcessId $runState.GameProcess.Id -Steps @($Plan.initializationSteps) `
                -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt') -DefaultTimeoutSeconds ([int]$Plan.maxStepSeconds)
            Invoke-RiffshotQaPlanSteps -ProcessId $runState.GameProcess.Id -Steps @($Plan.startRaceSteps) `
                -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt') -DefaultTimeoutSeconds ([int]$Plan.maxStepSeconds)
            $window = Get-RiffshotWindowInfo -ProcessId $runState.GameProcess.Id
            if ($window.Width -ne $Width -or $window.Height -ne $Height) {
                throw "Viewport de corrida esperado ${Width}x${Height}, observado $($window.Width)x$($window.Height)."
            }
            $runState.RaceStarted = $true
            return [pscustomobject]@{
                ProcessId = $runState.GameProcess.Id
                Executable = $readyWindow.ExecutablePath
                Window = $window
                StartupMode = $preflightState.StartupMode
                FocusAttempts = $focusResult.FocusAttempts
            }
        } -FailureContext {
            if ($runState.GameProcess) {
                Get-RiffshotQaProcessWindowDiagnostics -ProcessId $runState.GameProcess.Id `
                    -ExpectedExecutablePath $runState.Sandbox.Executable -SandboxPath $runState.Sandbox.Path
            } else { [pscustomobject]@{ ProcessStarted = $false } }
        }

        if (-not $racePassed -or -not $runState.RaceStarted) {
            Add-RiffshotQaBlockedDependents -Label $label -SampleCount $SampleCount `
                -Reason 'Navegação/corrida falhou após o smoke; benchmarks e perfil bloqueados.' `
                -BlockedBy "$label navegação/corrida" `
                -Results $Results
            return
        }

        for ($sample = 1; $sample -le $SampleCount; $sample++) {
            $sampleName = "$label-sample-$sample"
            [void](Invoke-RiffshotQaCase -Name "$sampleName benchmark" -Results $Results -Action {
                    $window = Get-RiffshotWindowInfo -ProcessId $runState.GameProcess.Id
                    if (-not $window.IsForeground -or $window.Width -ne $Width -or $window.Height -ne $Height) {
                        $diagnostic = New-RiffshotWindowFocusDiagnostic -Target $window -Foreground $window.Foreground
                        throw "PID, foco ou viewport mudaram antes da amostra; captura/entrada cancelada. Esperado ${Width}x${Height}, observado $($window.Width)x$($window.Height). $diagnostic"
                    }

                    $sampleDirectory = Join-Path $Artifacts $sampleName
                    [void][IO.Directory]::CreateDirectory($sampleDirectory)
                    $null = Save-RiffshotQaWindowCapture -ProcessId $runState.GameProcess.Id `
                        -Path (Join-Path $sampleDirectory 'before.png')
                    $csvPath = Join-Path $sampleDirectory 'presentmon.csv'
                    $telemetryPath = Join-Path $sampleDirectory 'system-telemetry.csv'
                    $stdoutPath = Join-Path $sampleDirectory 'presentmon.stdout.txt'
                    $stderrPath = Join-Path $sampleDirectory 'presentmon.stderr.txt'
                    $sessionName = "Riffshot-$runId-$sampleName"
                    $args = @('--process_id', [string]$runState.GameProcess.Id, '--timed', [string]$Seconds,
                        '--terminate_after_timed', '--stop_existing_session', '--output_file', $csvPath,
                        '--v1_metrics', '--no_track_input', '--session_name', $sessionName)
                    $argumentLine = ($args | ForEach-Object {
                        $v = [string]$_
                        if ($v -match '[\s"]') { '"' + $v.Replace('"', '\"') + '"' } else { $v }
                    }) -join ' '
                    $telemetryJob = $null
                    $pmProcess = $null
                    $keyDown = $false
                    try {
                        $telemetryJob = Start-RiffshotQaTelemetryJob -ProcessId $runState.GameProcess.Id -DurationSeconds $Seconds
                        $pmProcess = Start-Process -FilePath $PresentMon -ArgumentList $argumentLine `
                            -WorkingDirectory $sampleDirectory -PassThru -NoNewWindow `
                            -RedirectStandardOutput $stdoutPath -RedirectStandardError $stderrPath
                        Send-RiffshotQaKey -ProcessId $runState.GameProcess.Id -Key ([string]$Plan.throttleKey) -Action Down
                        $keyDown = $true
                        $wait = Wait-RiffshotOwnedProcess -Process $pmProcess -TimeoutSeconds ($Seconds + 45)
                        if ($wait.TimedOut) { throw 'PresentMon excedeu o timeout da amostra.' }
                        if ($wait.ExitCode -ne 0) {
                            $err = if (Test-Path -LiteralPath $stderrPath) { Get-Content -LiteralPath $stderrPath -Raw } else { '' }
                            throw "PresentMon exit $($wait.ExitCode): $err"
                        }
                    }
                    finally {
                        if ($keyDown) {
                            try { Send-RiffshotQaKey -ProcessId $runState.GameProcess.Id -Key ([string]$Plan.throttleKey) -Action Up } catch {}
                        }
                        if ($telemetryJob) {
                            $telemetry = Complete-RiffshotQaTelemetryJob -Job $telemetryJob `
                                -CsvPath $telemetryPath -DurationSeconds $Seconds -GraceSeconds 30
                        }
                    }
                    $metrics = Get-RiffshotPresentMonSummary -CsvPath $csvPath -ProcessId $runState.GameProcess.Id
                    $after = Save-RiffshotQaWindowCapture -ProcessId $runState.GameProcess.Id `
                        -Path (Join-Path $sampleDirectory 'after.png')
                    return [pscustomobject]@{
                        Resolution = "${Width}x${Height}"
                        Sample = $sample
                        Metrics = $metrics
                        Telemetry = $telemetry
                        Captures = @((Join-Path $sampleDirectory 'before.png'), $after.Path)
                        PresentMonCsv = $csvPath
                        TelemetryCsv = $telemetryPath
                    }
                } -FailureContext {
                    param($failure)
                    Get-RiffshotQaProcessWindowDiagnostics -ProcessId $runState.GameProcess.Id `
                        -ExpectedExecutablePath $runState.Sandbox.Executable -SandboxPath $runState.Sandbox.Path
            })
        }

        [void](Invoke-RiffshotQaCase -Name "$label conclusão/perfil" -Results $Results -Action {
                Invoke-RiffshotQaPlanSteps -ProcessId $runState.GameProcess.Id -Steps @($Plan.finishRaceSteps) `
                    -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt') -DefaultTimeoutSeconds ([int]$Plan.maxStepSeconds)
                if ($Plan.completionLogPattern) {
                    $deadline = [DateTime]::UtcNow.AddSeconds([int]$Plan.completionTimeoutSeconds)
                    do {
                        $log = Read-RiffshotQaAppLog -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt')
                        if ($log -match [string]$Plan.completionLogPattern) { break }
                        Start-Sleep -Milliseconds 250
                    } while ([DateTime]::UtcNow -lt $deadline)
                    if (-not $log -or $log -notmatch [string]$Plan.completionLogPattern) {
                        throw "Timeout aguardando conclusão da corrida ($($Plan.completionTimeoutSeconds)s)."
                    }
                }
                Invoke-RiffshotQaPlanSteps -ProcessId $runState.GameProcess.Id -Steps @($Plan.exitMatchSteps) `
                    -LogPath (Join-Path $runState.Sandbox.Path 'appLog.txt') -DefaultTimeoutSeconds ([int]$Plan.maxStepSeconds)
                $profilePath = Join-Path $runState.Sandbox.Path ([string]$Plan.profileFile)
                $profile = Test-RiffshotProfileArtifact -Path $profilePath -RequireExisting `
                    -ExpectedDifficulty ([string]$Plan.expectedDifficulty)
                Copy-Item -LiteralPath $profilePath -Destination (Join-Path $Artifacts "$label-profile.xml") -Force
                return $profile
        })
    }
    finally {
        if ($runState.GameProcess) {
            try {
                $runState.GameProcess.Refresh()
                if (-not $runState.GameProcess.HasExited) {
                    $close = Stop-RiffshotOwnedGame -Process $runState.GameProcess -SandboxPath $runState.Sandbox.Path
                    Write-Host "$label encerramento: $close"
                }
            }
            catch {
                $Results.Add([pscustomobject]@{
                    Name = "$label encerramento seguro"
                    Status = 'FAIL'
                    StartedUtc = [DateTime]::UtcNow.ToString('o')
                    DurationMs = 0
                    Message = $_.Exception.Message
                    Data = $null
                })
            }
            $runState.GameProcess.Dispose()
        }
        if ($runState.Sandbox -and -not $PreserveSandbox) {
            $stillRunning = $false
            if ($runState.GameProcess) {
                try { $runState.GameProcess.Refresh(); $stillRunning = -not $runState.GameProcess.HasExited } catch {}
            }
            if (-not $stillRunning -and (Test-Path -LiteralPath $runState.Sandbox.Path)) {
                Remove-Item -LiteralPath $runState.Sandbox.Root -Recurse -Force
            }
        }
    }
}

[void](Invoke-RiffshotQaCase -Name 'SelfTest offline' -Results $results -Action {
    & (Join-Path $PSScriptRoot 'Test-RiffshotQa.ps1')
    if (-not $?) { throw 'Self-test offline retornou falha.' }
})

[void](Invoke-RiffshotQaCase -Name 'Revisão estática do contrato QHD' -Results $results -Action {
    $driver = Get-Content -LiteralPath (Join-Path $repoRoot 'src\Rock3dEngine\source\graph\Driver\D3D9RenderDriver.cpp') -Raw
    $base = Get-Content -LiteralPath (Join-Path $repoRoot 'src\Rock3dEngine\source\graph\Driver\RenderDriver.cpp') -Raw
    if ($driver -match 'cMaxResWidth|cMaxResHeight|cMinResWidth|cMinResHeight') {
        throw 'Foi encontrado novamente um teto de resolução no driver D3D9.'
    }
    if ($base -match 'cMaxResWidth|cMaxResHeight|cMinResWidth|cMinResHeight') {
        throw 'Foi encontrado novamente um teto de resolução no RenderDriver.'
    }
    if ($driver -notmatch 'EnumAdapterModes' -or $driver -notmatch 'FindNearMode') {
        throw 'A enumeração dos modos D3D9 ou a seleção de modo não foi encontrada.'
    }
    return 'sem teto legado de resolução; enumeração D3D9 e seleção por modo presentes'
})

[void](Invoke-RiffshotQaCase -Name 'Diagnóstico estático de persistência de perfil' -Results $results -Action {
    $raceCpp = Get-Content -LiteralPath (Join-Path $repoRoot 'src\Rock3dGame\source\game\Race.cpp') -Raw
    $resourceCpp = Get-Content -LiteralPath (Join-Path $repoRoot 'src\LexStd\source\lslResource.cpp') -Raw
    $saveCalls = [regex]::Matches($raceCpp, 'SaveGameFile\(\)')
    if ($saveCalls.Count -lt 1 -or $raceCpp -notmatch 'NewOutStream\("Profile\\\\') {
        throw 'Fluxo esperado Race::Profile::SaveGameFile não reconhecido.'
    }
    $hasDirectoryCreation = $raceCpp -match 'create_directories\s*\(\s*profileDirectory'
    if (-not $hasDirectoryCreation -and $resourceCpp -match 'basic_ofstream') {
        throw 'Falha de perfil reproduzida estaticamente: SaveGameFile grava em Profile\\<nome>.xml, NewOutStream usa ofstream sem criar o diretório pai.'
    }
    return 'SaveGameFile garante o diretório Profile antes de abrir o stream de saída'
})

if ($PresentMonPath) {
    [void](Invoke-RiffshotQaCase -Name 'PresentMon CLI disponível' -Results $results -Action {
        $path = (Resolve-Path -LiteralPath $PresentMonPath -ErrorAction Stop).Path
        $signature = Get-AuthenticodeSignature -FilePath $path
        if ($signature.Status -notin @('Valid', 'NotSigned')) {
            throw "Assinatura Authenticode inválida: $($signature.Status)"
        }
        $file = Get-Item -LiteralPath $path -ErrorAction Stop
        if ($file.Length -le 0) {
            throw 'Executável PresentMon vazio.'
        }
        return [pscustomobject]@{
            Path = $path
            Length = $file.Length
            Signature = $signature.Status
            ProductVersion = [Diagnostics.FileVersionInfo]::GetVersionInfo($path).ProductVersion
        }
    })
}
else {
    $results.Add([pscustomobject]@{ Name = 'PresentMon CLI disponível'; Status = 'SKIPPED'; StartedUtc = [DateTime]::UtcNow.ToString('o'); DurationMs = 0; Message = 'Informe -PresentMonPath para validar o binário portátil.'; Data = $null })
}

if ($Mode -eq 'Offline' -and $runtimeSourceWasExplicit) {
    [void](Invoke-RiffshotQaCase -Name 'Auditoria offline de dependências do runtime' -Results $results -Action {
        $manifestInfo = Get-RiffshotQaRuntimeDependencyManifest `
            -ManifestPath (Join-Path $PSScriptRoot 'runtime-dependencies.json')
        $offlineDependencyState.Manifest = $manifestInfo.Manifest
        $offlineDependencyState.AssetRoot = [IO.Path]::GetFullPath((Join-Path $repoRoot `
            ([string]$manifestInfo.Manifest.externalAssetRoot)))
        $offlineDependencyState.Audit = Test-RiffshotQaRuntimeDependencies `
            -RuntimeSource $RuntimeSource -ExternalAssetRoot $offlineDependencyState.AssetRoot `
            -Manifest $offlineDependencyState.Manifest -RepoRoot $repoRoot
        if (-not $offlineDependencyState.Audit.Valid) {
            throw ("Dependências ausentes ou inconsistentes: " +
                ($offlineDependencyState.Audit.Missing -join '; '))
        }
        return $offlineDependencyState.Audit.ReportSummary
    } -FailureContext {
        [pscustomobject]@{
            Audit = if ($offlineDependencyState.Audit) { $offlineDependencyState.Audit.ReportSummary } else { $null }
            ExternalAssetRoot = $offlineDependencyState.AssetRoot
        }
    })
}

if ($Mode -eq 'Runtime') {
    if (-not $AllowGameLaunch) {
        $results.Add([pscustomobject]@{ Name = 'Runtime gate'; Status = 'BLOCKED'; StartedUtc = [DateTime]::UtcNow.ToString('o'); DurationMs = 0; Message = 'Runtime exige -AllowGameLaunch e autorização explícita do proprietário.'; Data = $null })
    }
    elseif (-not $ScenarioPlan -or -not $PresentMonPath) {
        $results.Add([pscustomobject]@{ Name = 'Preflight runtime'; Status = 'BLOCKED'; StartedUtc = [DateTime]::UtcNow.ToString('o'); DurationMs = 0; Message = 'Informe -ScenarioPlan e -PresentMonPath; a suíte não adivinha cenário nem benchmark.'; Data = $null })
    }
    else {
        $preflightState = @{
            Plan = $null
            PresentMon = $null
            Runtime = $null
            StartupCapability = $null
            StartupMode = 'menu'
            DependencyManifest = $null
            DependencyAudit = $null
            ExternalAssetRoot = $null
        }
        $preflightPassed = Invoke-RiffshotQaCase -Name 'Preflight de runtime isolado' -Results $results -Action {
            if (-not (Test-Path -LiteralPath $ScenarioPlan -PathType Leaf)) {
                throw "Plano de cenário inexistente: $ScenarioPlan"
            }
            if ($DurationSeconds -lt 1 -or $SamplesPerResolution -lt 1 -or $SamplesPerResolution -gt 20) {
                throw 'DurationSeconds precisa ser positivo; SamplesPerResolution deve estar entre 1 e 20.'
            }
            $preflightState.Plan = Get-Content -LiteralPath $ScenarioPlan -Raw | ConvertFrom-Json -ErrorAction Stop
            foreach ($field in @('scenarioName', 'throttleKey', 'initializationSteps', 'startRaceSteps',
                    'finishRaceSteps', 'exitMatchSteps', 'profileFile', 'expectedDifficulty',
                    'windowTimeoutSeconds', 'maxStepSeconds')) {
                if ($null -eq $preflightState.Plan.$field) { throw "Plano de cenário sem campo obrigatório '$field'." }
            }
            if ([string]$preflightState.Plan.throttleKey -notin @('UP','W')) {
                throw 'throttleKey deve ser UP (teclado legado) ou W.'
            }
            if ([int]$preflightState.Plan.windowTimeoutSeconds -lt 1 -or
                [int]$preflightState.Plan.windowTimeoutSeconds -gt 300 -or
                [int]$preflightState.Plan.maxStepSeconds -lt 1 -or
                [int]$preflightState.Plan.maxStepSeconds -gt 300) {
                throw 'windowTimeoutSeconds e maxStepSeconds devem estar entre 1 e 300.'
            }
            if ([string]$preflightState.Plan.profileFile -notmatch '^Profile[\\/][^\\/]+\.xml$') {
                throw 'profileFile deve ser um arquivo XML direto dentro de Profile\\.'
            }
            if ($preflightState.Plan.completionLogPattern -and
                ([int]$preflightState.Plan.completionTimeoutSeconds -lt 1 -or
                 [int]$preflightState.Plan.completionTimeoutSeconds -gt 1800)) {
                throw 'completionTimeoutSeconds deve estar entre 1 e 1800 quando completionLogPattern for configurado.'
            }
            if (@($preflightState.Plan.initializationSteps).Count -eq 0 -or @($preflightState.Plan.startRaceSteps).Count -eq 0) {
                throw 'initializationSteps e startRaceSteps precisam ter ao menos uma etapa explícita.'
            }
            $validKeys = @('ENTER','ESC','UP','DOWN','LEFT','RIGHT','SPACE','W','A','S','D')
            foreach ($step in @($preflightState.Plan.initializationSteps) + @($preflightState.Plan.startRaceSteps) +
                    @($preflightState.Plan.finishRaceSteps) + @($preflightState.Plan.exitMatchSteps)) {
                if ([string]$step.action -notin @('wait','key','keyHold','waitLog')) {
                    throw "Ação inválida no plano: '$($step.action)'."
                }
                if ($step.action -in @('key','keyHold') -and [string]$step.key -notin $validKeys) {
                    throw "Tecla inválida no plano: '$($step.key)'."
                }
            }
            $preflightState.PresentMon = (Resolve-Path -LiteralPath $PresentMonPath -ErrorAction Stop).Path
            $runtime = (Resolve-Path -LiteralPath $RuntimeSource -ErrorAction Stop).Path
            $dependencyManifestPath = Join-Path $PSScriptRoot 'runtime-dependencies.json'
            $dependencyManifestResult = Get-RiffshotQaRuntimeDependencyManifest -ManifestPath $dependencyManifestPath
            $preflightState.DependencyManifest = $dependencyManifestResult.Manifest
            $preflightState.ExternalAssetRoot = [IO.Path]::GetFullPath((Join-Path $repoRoot `
                ([string]$preflightState.DependencyManifest.externalAssetRoot)))
            $preflightState.DependencyAudit = Test-RiffshotQaRuntimeDependencies `
                -RuntimeSource $runtime `
                -ExternalAssetRoot $preflightState.ExternalAssetRoot `
                -Manifest $preflightState.DependencyManifest `
                -RepoRoot $repoRoot
            if (-not $preflightState.DependencyAudit.Valid) {
                throw ("Dependências de runtime ausentes ou inconsistentes; nenhum jogo foi iniciado: " +
                    ($preflightState.DependencyAudit.Missing -join '; '))
            }
            $preflightState.StartupCapability = Get-RiffshotWindowsRaceStartupCapability `
                -GameModeSourcePath (Join-Path $repoRoot 'src\Rock3dGame\source\game\GameMode.cpp')
            $preflightState.StartupMode = $preflightState.StartupCapability.StartupMode
            $preflightState.Runtime = $runtime
            [void][IO.Directory]::CreateDirectory([IO.Path]::GetFullPath($SandboxRoot))
            [void][IO.Directory]::CreateDirectory([IO.Path]::GetFullPath($ReportDirectory))
            return [pscustomobject]@{
                Scenario = [string]$preflightState.Plan.scenarioName
                RuntimeSource = $runtime
                PresentMon = $preflightState.PresentMon
                Resolutions = @('1920x1080', '2560x1440')
                StartupMode = $preflightState.StartupMode
                StartupCapability = $preflightState.StartupCapability
                DependencyManifest = $dependencyManifestResult.ManifestPath
                DependencyAudit = $preflightState.DependencyAudit.ReportSummary
            }
        } -FailureContext {
            [pscustomobject]@{
                DependencyAudit = if ($preflightState.DependencyAudit) {
                    $preflightState.DependencyAudit.ReportSummary
                } else { $null }
                ExternalAssetRoot = $preflightState.ExternalAssetRoot
            }
        }
        if ($preflightPassed) {
            $artifactRoot = Join-Path $ReportDirectory $runId
            [void][IO.Directory]::CreateDirectory($artifactRoot)
            foreach ($resolution in @(@{ Width = 1920; Height = 1080 }, @{ Width = 2560; Height = 1440 })) {
                [void](Invoke-RiffshotQaRunResolution -Width $resolution.Width -Height $resolution.Height `
                    -Plan $preflightState.Plan -RuntimePath $preflightState.Runtime -PresentMon $preflightState.PresentMon `
                     -SandboxParent $SandboxRoot -Artifacts $artifactRoot `
                     -Seconds $DurationSeconds -SampleCount $SamplesPerResolution `
                     -PreserveSandbox ([bool]$KeepSandbox) `
                     -DependencyAudit $preflightState.DependencyAudit -Results $results)
            }
        }
    }
}
else {
    $results.Add([pscustomobject]@{ Name = 'Runtime (corridas, capturas e persistência real)'; Status = 'SKIPPED'; StartedUtc = [DateTime]::UtcNow.ToString('o'); DurationMs = 0; Message = 'Modo Offline: nenhum processo do jogo foi iniciado, restaurado, focado ou recebeu entrada.'; Data = $null })
}

$benchmarkRows = @($results | Where-Object {
    $_.Status -eq 'PASS' -and $_.Name -match '^(fhd|qhd)-sample-\d+ benchmark$' -and $_.Data.Metrics
})
if ($Mode -eq 'Runtime') {
    $fhd = @($benchmarkRows | Where-Object { $_.Name -like 'fhd-*' } | ForEach-Object { $_.Data.Metrics })
    $qhd = @($benchmarkRows | Where-Object { $_.Name -like 'qhd-*' } | ForEach-Object { $_.Data.Metrics })
    $comparisonStatus = if ($fhd.Count -eq $SamplesPerResolution -and $qhd.Count -eq $SamplesPerResolution) { 'PASS' } else { 'BLOCKED' }
    $comparisonMessage = if ($comparisonStatus -eq 'PASS') {
        'Comparação FHD/QHD resumida por mediana das amostras; métricas individuais e condições estão nos resultados.'
    } else {
        'Comparação incompleta: não houve todas as amostras concluídas em ambas as resoluções.'
    }
    $results.Add([pscustomobject]@{
        Name = 'Comparação FHD versus QHD'
        Status = $comparisonStatus
        StartedUtc = [DateTime]::UtcNow.ToString('o')
        DurationMs = 0
        Message = $comparisonMessage
        Data = if ($fhd.Count -gt 0 -and $qhd.Count -gt 0) {
            $fhdFps = @($fhd | ForEach-Object { $_.AverageFps } | Sort-Object)
            $qhdFps = @($qhd | ForEach-Object { $_.AverageFps } | Sort-Object)
            $fhdP99 = @($fhd | ForEach-Object { $_.P99FrameTimeMs } | Sort-Object)
            $qhdP99 = @($qhd | ForEach-Object { $_.P99FrameTimeMs } | Sort-Object)
            [pscustomobject]@{
                FhdSamples = $fhd.Count
                QhdSamples = $qhd.Count
                FhdMedianFps = $fhdFps[[math]::Floor($fhdFps.Count / 2)]
                QhdMedianFps = $qhdFps[[math]::Floor($qhdFps.Count / 2)]
                FhdMedianP99FrameTimeMs = $fhdP99[[math]::Floor($fhdP99.Count / 2)]
                QhdMedianP99FrameTimeMs = $qhdP99[[math]::Floor($qhdP99.Count / 2)]
                QhdFpsChangePercent = if ($fhdFps[[math]::Floor($fhdFps.Count / 2)] -gt 0) {
                    [math]::Round((($qhdFps[[math]::Floor($qhdFps.Count / 2)] /
                        $fhdFps[[math]::Floor($fhdFps.Count / 2)]) - 1) * 100, 2)
                } else { $null }
            }
        } else { $null }
    })
}

$runtimeExe = Join-Path $RuntimeSource 'RRR3d.exe'
$runtimeVersion = $null
$runtimeHash = $null
if (Test-Path -LiteralPath $runtimeExe -PathType Leaf) {
    $runtimeVersion = [Diagnostics.FileVersionInfo]::GetVersionInfo($runtimeExe).FileVersion
    $runtimeHash = (Get-FileHash -LiteralPath $runtimeExe -Algorithm SHA256).Hash
}
$metadata = @{
    RunId = $runId
    Mode = $Mode
    RuntimeSource = [IO.Path]::GetFullPath($RuntimeSource)
    RuntimeExecutableVersion = $runtimeVersion
    RuntimeExecutableSha256 = $runtimeHash
    DurationSeconds = $DurationSeconds
    SamplesPerResolution = $SamplesPerResolution
    Resolutions = @('1920x1080', '2560x1440')
    GameLaunchAuthorized = [bool]$AllowGameLaunch
    ScenarioPlan = if ($ScenarioPlan) { [IO.Path]::GetFullPath($ScenarioPlan) } else { $null }
    Scenario = if ($Mode -eq 'Runtime' -and $preflightState.Plan) { [string]$preflightState.Plan.scenarioName } else { $null }
    StartupMode = if ($Mode -eq 'Runtime') { $preflightState.StartupMode } else { $null }
    StartupCapability = if ($Mode -eq 'Runtime') { $preflightState.StartupCapability } else { $null }
    DependencyManifest = if ($preflightState.DependencyAudit -or $offlineDependencyState.Audit) {
        Join-Path $PSScriptRoot 'runtime-dependencies.json'
    } else { $null }
    RuntimeDependencyAudit = if ($preflightState.DependencyAudit) {
        $preflightState.DependencyAudit.ReportSummary
    } elseif ($offlineDependencyState.Audit) {
        $offlineDependencyState.Audit.ReportSummary
    } else { $null }
    Machine = $env:COMPUTERNAME
    OperatingSystem = [Environment]::OSVersion.VersionString
    PowerShellVersion = $PSVersionTable.PSVersion.ToString()
    CaptureMethod = 'PresentMon por PID; telemetria de processo/contadores GPU disponíveis; captura de desktop da janela em foco.'
    Worktree = $repoRoot
}
$report = Export-RiffshotQaReport -Results $results -OutputPath $reportPath -Metadata $metadata
$csvPath = [IO.Path]::ChangeExtension($reportPath, '.csv')
$results | Select-Object Name, Status, DurationMs, Message |
    Export-Csv -LiteralPath $csvPath -NoTypeInformation -Encoding UTF8

$report.Summary | Format-List
Write-Host "Relatório JSON: $reportPath"
Write-Host "Resumo CSV:     $csvPath"
if ($report.Summary.Failed -gt 0) {
    exit 1
}
if ($report.Summary.Blocked -gt 0) {
    exit 2
}
