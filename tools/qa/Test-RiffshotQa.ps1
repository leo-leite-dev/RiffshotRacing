[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$modulePath = Join-Path $PSScriptRoot 'RiffshotQa.psm1'
Import-Module $modulePath -Force

$script:checks = 0
$script:failures = 0
function Assert-Qa {
    param([bool]$Condition, [string]$Message)
    $script:checks++
    if (-not $Condition) {
        $script:failures++
        Write-Host "FAIL $Message" -ForegroundColor Red
    }
}

$scriptFiles = @($modulePath, $PSCommandPath, (Join-Path $PSScriptRoot 'Invoke-RiffshotQa.ps1'))
foreach ($scriptFile in $scriptFiles) {
    $tokens = $null
    $parseErrors = $null
    [void][System.Management.Automation.Language.Parser]::ParseFile(
        $scriptFile, [ref]$tokens, [ref]$parseErrors)
    Assert-Qa ($parseErrors.Count -eq 0) "PowerShell parser aceita $(Split-Path -Leaf $scriptFile)"
}

$module = Get-Module RiffshotQa
& $module {
    Initialize-RiffshotQaNativeMethods
    $null = New-Object RiffshotQaNative+RECT
}
Assert-Qa ($?) 'declarações nativas de janela compilam sem chamar/iniciar o jogo'

$focusDiagnostic = New-RiffshotWindowFocusDiagnostic `
    -Target ([pscustomobject]@{ ProcessId = 4321; Handle = [IntPtr]0x1234; Title = 'QA target'; ClassName = 'TestWindow'; IsVisible = $true; IsMinimized = $false; Width = 800; Height = 600; ThreadId = 50 }) `
    -Foreground ([pscustomobject]@{ ProcessId = 9876; Handle = [IntPtr]0x5678; Title = 'Other app'; ClassName = 'OtherWindow'; ThreadId = 60 }) `
    -Attempts @([pscustomobject]@{ Method = 'SetForegroundWindow'; Result = $false }, [pscustomobject]@{ Method = 'AttachThreadInput'; Result = $false })
Assert-Qa ($focusDiagnostic -match 'target PID=4321' -and $focusDiagnostic -match 'HWND=0x1234' -and
    $focusDiagnostic -match 'foreground PID=9876' -and $focusDiagnostic -match 'AttachThreadInput=False') `
    'diagnóstico de foco identifica alvo, foreground e resultado das tentativas'

$startupLogChecker = Get-Command Get-RiffshotQaStartupLogStatus -ErrorAction SilentlyContinue
Assert-Qa ($null -ne $startupLogChecker) 'há uma interface offline para validar o smoke de inicialização'
if ($startupLogChecker) {
    $healthyStartupSmoke = Get-RiffshotQaStartupLogStatus -LogText 'game init menu'
    Assert-Qa ($healthyStartupSmoke.Passed -and $healthyStartupSmoke.InitializationMarkerObserved -and
        -not $healthyStartupSmoke.SharedDependencyFailure) `
        'smoke reconhece inicialização do menu sem erros de dependência compartilhada'
    $sharedDependencySmoke = Get-RiffshotQaStartupLogStatus -LogText @'
game init menu
Error: Unable to open Data\..\..\..\assets\ui\main-menu-rock-neon.png
'@
    Assert-Qa (-not $sharedDependencySmoke.Passed -and $sharedDependencySmoke.SharedDependencyFailure -and
        $sharedDependencySmoke.MissingDependencyPath -eq 'Data\..\..\..\assets\ui\main-menu-rock-neon.png') `
        'smoke classifica dependência compartilhada ausente no log antes de permitir benchmarks'
}

$sharedLog = Join-Path ([IO.Path]::GetTempPath()) ('riffshot-qa-applog-' + [guid]::NewGuid().ToString('N') + '.txt')
Assert-Qa ((Read-RiffshotQaAppLog -LogPath $sharedLog) -eq '') 'log ainda ausente retorna vazio'
try {
    $writer = [IO.FileStream]::new($sharedLog, [IO.FileMode]::CreateNew,
        [IO.FileAccess]::Write, [IO.FileShare]::ReadWrite)
    try {
        $first = [Text.Encoding]::UTF8.GetBytes("game init menu" + [Environment]::NewLine)
        $writer.Write($first, 0, $first.Length)
        $writer.Flush()
        Assert-Qa ((Read-RiffshotQaAppLog -LogPath $sharedLog) -match '^game init menu') 'leitura do log funciona com handle de escrita aberto'
        $next = [Text.Encoding]::UTF8.GetBytes("world LoadLevel" + [Environment]::NewLine)
        $writer.Write($next, 0, $next.Length)
        $writer.Flush()
        Assert-Qa ((Read-RiffshotQaAppLog -LogPath $sharedLog) -match 'world LoadLevel') 'leitura do log acompanha append sem bloquear o escritor'
    }
    finally { $writer.Dispose() }
}
finally { [IO.File]::Delete($sharedLog) }

$blockedDependencyCommand = Get-Command Add-RiffshotQaBlockedDependents -ErrorAction SilentlyContinue
Assert-Qa ($null -ne $blockedDependencyCommand) 'há uma interface de gate para os testes dependentes do smoke'
if ($blockedDependencyCommand) {
    $blockedDependents = [System.Collections.Generic.List[object]]::new()
    Add-RiffshotQaBlockedDependents -Label 'fhd' -SampleCount 3 `
        -Reason 'smoke falhou: dependência compartilhada ausente' -Results $blockedDependents
    Assert-Qa ($blockedDependents.Count -eq 5 -and
        @($blockedDependents | Where-Object { $_.Status -ne 'BLOCKED' }).Count -eq 0 -and
        @($blockedDependents | Where-Object { $_.Name -match 'sample-1 benchmark' }).Count -eq 1 -and
        @($blockedDependents | Where-Object { $_.Name -match 'conclusão/perfil' }).Count -eq 1) `
        'falha do smoke bloqueia navegação, todas as amostras e persistência dependentes'
}

$gameModeSource = Join-Path $PSScriptRoot '..\..\src\Rock3dGame\source\game\GameMode.cpp'
$startupCapability = Get-RiffshotWindowsRaceStartupCapability -GameModeSourcePath $gameModeSource
Assert-Qa (-not $startupCapability.DirectRaceStartupOnWindows -and
    $startupCapability.GuardedDefinition -and $startupCapability.GuardedCall) `
    'self-test confirma que o atalho AutoRace está compilado apenas fora do Windows'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
$dependencyManifestResult = Get-RiffshotQaRuntimeDependencyManifest `
    -ManifestPath (Join-Path $PSScriptRoot 'runtime-dependencies.json')
$requiredUiAssets = @(Get-RiffshotQaExternalAssetFiles -Manifest $dependencyManifestResult.Manifest -RepoRoot $repoRoot)
$missingUiAssets = @($requiredUiAssets | Where-Object {
    -not (Test-Path -LiteralPath (Join-Path (Join-Path $repoRoot 'assets') ([string]$_).Replace('/', '\')) -PathType Leaf)
})
Assert-Qa ($requiredUiAssets.Count -eq 34 -and $missingUiAssets.Count -eq 0 -and
    $requiredUiAssets -contains 'ui/character-selection/portraits/drak-mare.png' -and
    $requiredUiAssets -notcontains 'ui/character-selection/portraits/drax-mare.png') 'manifesto confere os 34 recursos externos do menu, incluindo alias do retrato de Drax'

$temp = Join-Path ([IO.Path]::GetTempPath()) ('riffshot-qa-selftest-' + [guid]::NewGuid().ToString('N'))
$source = Join-Path $temp 'runtime-fixture'
$assetSource = Join-Path $temp 'asset-fixture'
$sandboxRoot = Join-Path $temp 'sandboxes'
$artifacts = Join-Path $temp 'artifacts'
try {
    [void][IO.Directory]::CreateDirectory($source)
    [void][IO.Directory]::CreateDirectory((Join-Path $source 'Data\World1\Texture'))
    [void][IO.Directory]::CreateDirectory((Join-Path $assetSource 'ui'))
    [void][IO.Directory]::CreateDirectory($sandboxRoot)
    [void][IO.Directory]::CreateDirectory($artifacts)
    [IO.File]::WriteAllText((Join-Path $source 'RRR3d.exe'), 'fixture-not-an-executable')
    [IO.File]::WriteAllText((Join-Path $source 'Rock3dGame.dll'), 'fixture-game-dll')
    [IO.File]::WriteAllText((Join-Path $source 'NetLib.dll'), 'fixture-net-dll')
    foreach ($config in @('game.xml','db.xml','garage.xml','workshop.xml','tournamet.xml','achievment.xml')) {
        [IO.File]::WriteAllText((Join-Path $source $config), '<root />')
    }
    [IO.File]::WriteAllText((Join-Path $source 'user.xml'), '<root><resolution>1920 1080</resolution></root>')
    [IO.File]::WriteAllText((Join-Path $source 'race.xml'), '<raceRoot><profiles /></raceRoot>')
    [IO.File]::WriteAllText((Join-Path $source 'Data\World1\track.r3d'), 'fixture-model')
    [IO.File]::WriteAllText((Join-Path $source 'Data\World1\track.r3d.duplicate1'), 'fixture-model')
    [IO.File]::WriteAllText((Join-Path $source 'Data\World1\Texture\surface.dds'), 'fixture-texture')
    [IO.File]::WriteAllText((Join-Path $assetSource 'ui\main-menu.png'), 'fixture-main-menu')
    [void][IO.Directory]::CreateDirectory((Join-Path $assetSource 'ui\character-selection'))
    [IO.File]::WriteAllText((Join-Path $assetSource 'ui\character-selection\portrait.png'), 'fixture-pilot')
    [IO.File]::WriteAllText((Join-Path $assetSource 'ui\unused-large.png'), 'must not be copied')
    [void][IO.Directory]::CreateDirectory((Join-Path $source 'Profile'))
    [IO.File]::WriteAllText((Join-Path $source 'Profile\existing.xml'), '<profile />')
    [IO.File]::WriteAllText((Join-Path $source 'appLog.txt'), 'source log must not leak')
    [IO.File]::WriteAllText((Join-Path $source 'quick-vehicle-shop.local'), 'source launch marker must not leak')

    $dependencyManifest = [pscustomobject]@{
        requiredRuntimeFiles = @('RRR3d.exe','Rock3dGame.dll','NetLib.dll','user.xml','race.xml',
            'game.xml','db.xml','garage.xml','workshop.xml','tournamet.xml','achievment.xml')
        requiredDataDirectories = @('World1\Texture')
        requiredDataExtensions = @('.r3d','.dds')
        externalAssetRuntimeLookupPrefix = 'Data/../../../assets'
        externalAssetFiles = @('ui/main-menu.png','ui/character-selection/portrait.png')
        systemFonts = @()
        redundantDataFileSuffixes = @('.duplicate1')
    }
    $dependencyAudit = Test-RiffshotQaRuntimeDependencies -RuntimeSource $source `
        -ExternalAssetRoot $assetSource -Manifest $dependencyManifest
    Assert-Qa ($dependencyAudit.Valid -and $dependencyAudit.ExternalAssetFiles.Count -eq 2 -and
        $dependencyAudit.VerifiedRedundantDataFiles.Count -eq 1) `
        'preflight valida configs, DLLs, modelos, texturas e assets externos necessários'

    $missingAssetManifest = [pscustomobject]@{
        requiredRuntimeFiles = @('RRR3d.exe')
        requiredDataDirectories = @()
        requiredDataExtensions = @()
        externalAssetRuntimeLookupPrefix = 'Data/../../../assets'
        externalAssetFiles = @('ui/missing-font-atlas.png')
        systemFonts = @()
        redundantDataFileSuffixes = @()
    }
    $missingAudit = Test-RiffshotQaRuntimeDependencies -RuntimeSource $source `
        -ExternalAssetRoot $assetSource -Manifest $missingAssetManifest
    Assert-Qa (-not $missingAudit.Valid -and $missingAudit.Missing[0] -match 'ui/missing-font-atlas.png') `
        'preflight lista dependências externas ausentes antes de iniciar o jogo'

    $sandbox = New-RiffshotQaSandbox -RuntimeSource $source -ExternalAssetRoot $assetSource `
        -ExternalAssetFiles $dependencyAudit.ExternalAssetFiles `
        -ExternalAssetRuntimeLookupPrefix $dependencyAudit.ExternalAssetRuntimeLookupPrefix `
        -RedundantDataFilePaths @($dependencyAudit.VerifiedRedundantDataFiles | ForEach-Object { $_.Path }) `
        -SandboxRoot $sandboxRoot -Name 'offline-copy'
    Assert-Qa (Test-Path -LiteralPath $sandbox.Executable -PathType Leaf) 'sandbox copia o executável de fixture'
    Assert-Qa (Test-Path -LiteralPath (Join-Path $sandbox.Path 'race.xml') -PathType Leaf) 'sandbox copia os dados de corrida'
    Assert-Qa (-not (Test-Path -LiteralPath (Join-Path $sandbox.Path 'Profile'))) 'sandbox não compartilha/cria perfil preexistente'
    Assert-Qa (-not (Test-Path -LiteralPath (Join-Path $sandbox.Path 'appLog.txt'))) 'sandbox não copia log persistente da origem'
    Assert-Qa (-not (Test-Path -LiteralPath (Join-Path $sandbox.Path 'quick-vehicle-shop.local'))) 'sandbox não herda marcador local de inicialização'
    $runtimeAssetRoot = [IO.Path]::GetFullPath((Join-Path $sandbox.Path 'Data\..\..\..\assets'))
    $resolvedExternalAssets = @($dependencyAudit.ExternalAssetFiles | ForEach-Object {
        [IO.Path]::GetFullPath((Join-Path $runtimeAssetRoot ([string]$_).Replace('/', '\')))
    })
    $missingResolvedAssets = @($resolvedExternalAssets | Where-Object {
        -not (Test-Path -LiteralPath $_ -PathType Leaf)
    })
    $actualResolvedAssetFiles = @(Get-ChildItem -LiteralPath $runtimeAssetRoot -Recurse -File -ErrorAction SilentlyContinue)
    Assert-Qa ($missingResolvedAssets.Count -eq 0 -and
        $actualResolvedAssetFiles.Count -eq $dependencyAudit.ExternalAssetFiles.Count) `
        'todos os assets externos existem no caminho resolvido do WorkingDirectory real do executável'
    Assert-Qa (-not (Test-Path -LiteralPath (Join-Path $sandbox.Root 'assets'))) `
        'sandbox não mantém uma segunda árvore de assets fora do caminho relativo do runtime'
    Assert-Qa (-not (Test-Path -LiteralPath (Join-Path $sandbox.Path 'Data\World1\track.r3d.duplicate1')) -and
        (Test-Path -LiteralPath (Join-Path $sandbox.Path 'Data\World1\track.r3d'))) `
        'sandbox omite somente duplicata byte-idêntica após verificação SHA-256'
    Assert-Qa ([IO.Path]::GetFullPath((Join-Path $sandbox.Path 'Data\..\..\..\assets')) -eq
        [IO.Path]::GetFullPath((Join-Path $sandbox.Root 'payload\assets'))) `
        'layout do executável resolve Data\..\..\..\assets dentro do próprio sandbox'
    Assert-Qa ([IO.Path]::GetFullPath($sandbox.AssetPath) -eq $runtimeAssetRoot) `
        'sandbox reporta a raiz externa resolvida a partir do WorkingDirectory efetivo'
    $sandboxResolution = Set-RiffshotQaResolution -UserXmlPath (Join-Path $sandbox.Path 'user.xml') -Width 2560 -Height 1440
    [xml]$sourceConfig = Get-Content -LiteralPath (Join-Path $source 'user.xml') -Raw
    Assert-Qa ($sandboxResolution -eq '2560 1440' -and $sourceConfig.root.resolution -eq '1920 1080') 'resolução só muda na cópia descartável'
    $refusedOverwrite = $false
    try {
        $null = New-RiffshotQaSandbox -RuntimeSource $source -ExternalAssetRoot $assetSource `
            -ExternalAssetFiles $dependencyAudit.ExternalAssetFiles `
            -ExternalAssetRuntimeLookupPrefix $dependencyAudit.ExternalAssetRuntimeLookupPrefix `
            -RedundantDataFilePaths @($dependencyAudit.VerifiedRedundantDataFiles | ForEach-Object { $_.Path }) `
            -SandboxRoot $sandboxRoot -Name 'offline-copy'
    }
    catch {
        $refusedOverwrite = $true
    }
    Assert-Qa $refusedOverwrite 'sandbox preexistente nunca é sobrescrito'

    $results = [System.Collections.Generic.List[object]]::new()
    [void](Invoke-RiffshotQaCase -Name 'falha fixture' -Results $results -Action { throw 'falha injetada' })
    [void](Invoke-RiffshotQaCase -Name 'continua após falha' -Results $results -Action { 'continua' })
    Assert-Qa ($results.Count -eq 2 -and $results[0].Status -eq 'FAIL' -and $results[1].Status -eq 'PASS') 'falha de etapa não impede etapa independente'
    $focusResults = [System.Collections.Generic.List[object]]::new()
    [void](Invoke-RiffshotQaCase -Name 'falha foco diagnosticada' -Results $focusResults `
        -Action { throw 'foco negado' } `
        -FailureContext { [pscustomobject]@{ TargetHwnd = '0x1234'; ForegroundHwnd = '0x5678' } })
    Assert-Qa ($focusResults[0].Data.TargetHwnd -eq '0x1234' -and
        $focusResults[0].Data.ForegroundHwnd -eq '0x5678') `
        'contexto HWND/foreground de uma falha é persistido no campo Data do relatório'

    $csv = Join-Path $PSScriptRoot 'fixtures\presentmon-v2-sample.csv'
    $metrics = Get-RiffshotPresentMonSummary -CsvPath $csv -ProcessId 1234
    Assert-Qa ($metrics.FrameCount -eq 3) 'parser filtra por PID e exclui presents descartados'
    Assert-Qa ([math]::Abs($metrics.AverageFps - 50) -lt 0.001) 'FPS médio deriva da duração de frames apresentados'
    Assert-Qa ([math]::Abs($metrics.OnePercentLowFps - (1000.0 / 30.0)) -lt 0.001) '1% low usa a média do 1% de frametimes mais lentos'

    $missing = Test-RiffshotProfileArtifact -Path (Join-Path $sandbox.Path 'Profile\skirmish.xml')
    Assert-Qa ($missing.Status -eq 'EXPECTED-ABSENT') 'ausência inicial de perfil é distinguida de falha de persistência'

    $profileDir = Join-Path $sandbox.Path 'Profile'
    [void][IO.Directory]::CreateDirectory($profileDir)
    $profilePath = Join-Path $profileDir 'skirmish.xml'
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'fixtures\profile-skirmish.xml') -Destination $profilePath
    $profile = Test-RiffshotProfileArtifact -Path $profilePath -RequireExisting -ExpectedDifficulty 'gdEasy'
    Assert-Qa ($profile.Status -eq 'PRESENT' -and $profile.Difficulty -eq 'gdEasy') 'parser valida perfil persistido e campo legado dfficulty'
    $missingRequiredFailed = $false
    try {
        $null = Test-RiffshotProfileArtifact -Path (Join-Path $sandbox.Path 'Profile\missing.xml') -RequireExisting
    }
    catch {
        $missingRequiredFailed = $true
    }
    Assert-Qa $missingRequiredFailed 'perfil ausente após etapa de save é falha, não ausência inicial esperada'

    $telemetry = @(Import-Csv -LiteralPath (Join-Path $PSScriptRoot 'fixtures\system-telemetry-sample.csv'))
    Assert-Qa ($telemetry.Count -eq 2 -and [double]$telemetry[0].CpuPercent -eq 12.5 -and [int64]$telemetry[1].VramDedicatedBytes -gt 0) 'fixture de telemetria contém CPU/RAM/GPU/VRAM'

    $invalidStepFailed = $false
    try {
        Invoke-RiffshotQaPlanSteps -ProcessId 1 -Steps @(@{ action = 'not-an-action' }) -LogPath $artifacts `
            -DefaultTimeoutSeconds 2
    }
    catch {
        $invalidStepFailed = $true
    }
    Assert-Qa $invalidStepFailed 'ação inválida de plano falha antes de tentar interação'

    $start = New-Object Diagnostics.ProcessStartInfo
    $start.FileName = Join-Path $PSHOME 'powershell.exe'
    $start.Arguments = '-NoProfile -Command "Start-Sleep -Seconds 20"'
    $start.UseShellExecute = $false
    $child = [Diagnostics.Process]::Start($start)
    try {
        $readinessMessage = $null
        try {
            $null = Wait-RiffshotWindowReady -Process $child -TimeoutSeconds 1 -StableMilliseconds 100
        }
        catch {
            $readinessMessage = $_.Exception.Message
        }
        Assert-Qa ($readinessMessage -match 'Runtime readiness timeout' -and
            $readinessMessage -match "PID $($child.Id)" -and $readinessMessage -match 'HWND=0x0') `
            'readiness timeout diferencia processo vivo sem janela de runtime'

        $telemetryCsv = Join-Path $artifacts 'telemetry-selftest.csv'
        $job = Start-RiffshotQaTelemetryJob -ProcessId $child.Id -DurationSeconds 1
        $telemetryResult = Complete-RiffshotQaTelemetryJob -Job $job -CsvPath $telemetryCsv `
            -DurationSeconds 1 -GraceSeconds 10
        Assert-Qa ($telemetryResult.Samples -gt 0 -and $telemetryResult.MemorySamples -gt 0) 'telemetria coleta amostras reais de processo auxiliar sem jogo'

        $timeout = Wait-RiffshotOwnedProcess -Process $child -TimeoutSeconds 1
        Assert-Qa ($timeout.TimedOut -and $timeout.Exited) 'timeout encerra apenas o processo auxiliar iniciado pelo teste'
    }
    finally {
        $child.Dispose()
    }

    $reportPath = Join-Path $artifacts 'report.json'
    $reportResults = [System.Collections.Generic.List[object]]::new()
    $reportResults.Add([pscustomobject]@{ Name = 'fixture'; Status = 'PASS'; Message = 'ok' })
    $report = Export-RiffshotQaReport -Results $reportResults -OutputPath $reportPath -Metadata @{ Mode = 'offline-self-test' }
    Assert-Qa ((Test-Path -LiteralPath $reportPath) -and $report.Summary.Passed -eq 1) 'relatório JSON consolidado é gravado'
}
finally {
    if (Test-Path -LiteralPath $temp) {
        Remove-Item -LiteralPath $temp -Recurse -Force
    }
}

Write-Host "Self-test: $($script:checks - $script:failures)/$($script:checks) verificações passaram."
if ($script:failures -gt 0) {
    throw "Self-test falhou em $($script:failures) de $($script:checks) verificações."
}
