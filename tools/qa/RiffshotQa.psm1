Set-StrictMode -Version Latest

function Invoke-RiffshotQaCase {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $Name,
        [Parameter(Mandatory = $true)][scriptblock] $Action,
        [Parameter(Mandatory = $true)][AllowEmptyCollection()][System.Collections.Generic.List[object]] $Results,
        [scriptblock] $FailureContext
    )

    $started = [DateTime]::UtcNow
    try {
        $value = & $Action
        $Results.Add([pscustomobject]@{
            Name = $Name
            Status = 'PASS'
            StartedUtc = $started.ToString('o')
            DurationMs = [math]::Round(([DateTime]::UtcNow - $started).TotalMilliseconds, 1)
            Message = 'OK'
            Data = $value
        })
        return $true
    }
    catch {
        $failureData = $null
        if ($FailureContext) {
            try { $failureData = & $FailureContext $_ }
            catch { $failureData = [pscustomobject]@{ ContextCollectionError = $_.Exception.Message } }
        }
        $Results.Add([pscustomobject]@{
            Name = $Name
            Status = 'FAIL'
            StartedUtc = $started.ToString('o')
            DurationMs = [math]::Round(([DateTime]::UtcNow - $started).TotalMilliseconds, 1)
            Message = $_.Exception.Message
            Data = $failureData
        })
        return $false
    }
}

function Get-RiffshotQaRuntimeDependencyManifest {
    [CmdletBinding()]
    param([Parameter(Mandatory = $true)][string] $ManifestPath)

    $manifestFile = (Resolve-Path -LiteralPath $ManifestPath -ErrorAction Stop).Path
    $manifest = Get-Content -LiteralPath $manifestFile -Raw -ErrorAction Stop |
        ConvertFrom-Json -ErrorAction Stop
    if ($manifest.schemaVersion -ne 1) {
        throw "Versão de manifesto de dependências não suportada: $($manifest.schemaVersion)"
    }
    foreach ($field in @('requiredRuntimeFiles','requiredDataDirectories','requiredDataExtensions',
            'pilotCatalogSource','externalAssetRoot','externalAssetFiles','pilotAssetDirectories',
            'pilotPlanetAssetDirectory','sharedVoltarisPlanetAsset','systemFonts',
            'redundantDataFileSuffixes','profilePolicy','externalAssetRuntimeLookupPrefix')) {
        if ($null -eq $manifest.$field) {
            throw "Manifesto de dependências sem campo '$field'."
        }
    }

    return [pscustomobject]@{
        Manifest = $manifest
        ManifestPath = $manifestFile
        ManifestDirectory = [IO.Path]::GetDirectoryName($manifestFile)
    }
}

function Get-RiffshotQaExternalAssetFiles {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][object] $Manifest,
        [Parameter(Mandatory = $true)][string] $RepoRoot
    )

    $catalogPath = Join-Path $RepoRoot ([string]$Manifest.pilotCatalogSource)
    $catalog = Get-Content -LiteralPath $catalogPath -Raw -ErrorAction Stop
    $pilotMatches = [regex]::Matches(
        $catalog,
        'MakePilot\("(?<id>[^"]+)"[\s\S]*?L"[^"]+"\s*,\s*"(?<origin>[^"]+)"')
    if ($pilotMatches.Count -eq 0) {
        throw "Nenhum piloto foi extraído do catálogo: $catalogPath"
    }

    $files = [System.Collections.Generic.List[string]]::new()
    foreach ($path in @($Manifest.externalAssetFiles)) {
        $files.Add(([string]$path).Replace('\','/'))
    }
    $voltarisAdded = $false
    foreach ($pilotMatch in $pilotMatches) {
        $pilotId = $pilotMatch.Groups['id'].Value
        foreach ($directory in @($Manifest.pilotAssetDirectories)) {
            $assetId = if ($pilotId -eq 'drax-mare' -and ([string]$directory).TrimEnd('/').EndsWith('/portraits')) {
                'drak-mare'
            } else { $pilotId }
            $files.Add(("{0}/{1}.png" -f ([string]$directory).TrimEnd('/'), $assetId))
        }
        if ($pilotMatch.Groups['origin'].Value -eq 'voltaris') {
            if (-not $voltarisAdded) {
                $files.Add(([string]$Manifest.sharedVoltarisPlanetAsset).Replace('\','/'))
                $voltarisAdded = $true
            }
        }
        else {
            $files.Add(("{0}/{1}-planet.png" -f
                ([string]$Manifest.pilotPlanetAssetDirectory).TrimEnd('/'), $pilotId))
        }
    }

    if (-not $voltarisAdded) {
        throw 'Catálogo de pilotos não contém a origem voltaris exigida pelo caminho de planetas.'
    }
    $normalized = @($files | Select-Object -Unique | Sort-Object)
    foreach ($path in $normalized) {
        if ([IO.Path]::IsPathRooted($path) -or $path -match '(^|/)\.\.(?:/|$)') {
            throw "Caminho externo inseguro no manifesto de assets: $path"
        }
    }
    return $normalized
}

function Test-RiffshotQaRuntimeDependencies {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $RuntimeSource,
        [Parameter(Mandatory = $true)][string] $ExternalAssetRoot,
        [Parameter(Mandatory = $true)][object] $Manifest,
        [string] $RepoRoot
    )

    $runtime = [IO.Path]::GetFullPath((Resolve-Path -LiteralPath $RuntimeSource -ErrorAction Stop).Path)
    $assetRoot = [IO.Path]::GetFullPath((Resolve-Path -LiteralPath $ExternalAssetRoot -ErrorAction Stop).Path)
    $missing = [System.Collections.Generic.List[string]]::new()
    $runtimeFiles = @($Manifest.requiredRuntimeFiles | ForEach-Object {
        $relative = ([string]$_).Replace('/','\')
        if ([IO.Path]::IsPathRooted($relative) -or $relative -match '(^|\\)\.\.(?:\\|$)') {
            throw "Caminho de runtime inseguro no manifesto: $relative"
        }
        $full = Join-Path $runtime $relative
        if (-not (Test-Path -LiteralPath $full -PathType Leaf)) { $missing.Add("runtime:$relative") }
        $relative
    })
    $dataRoot = Join-Path $runtime 'Data'
    if (-not (Test-Path -LiteralPath $dataRoot -PathType Container)) {
        $missing.Add('runtime:Data/')
        $dataFiles = @()
    }
    else {
        $dataFiles = @(Get-ChildItem -LiteralPath $dataRoot -Recurse -File -Force -ErrorAction Stop)
    }

    foreach ($directory in @($Manifest.requiredDataDirectories)) {
        $path = Join-Path $dataRoot ([string]$directory)
        if (-not (Test-Path -LiteralPath $path -PathType Container)) {
            $missing.Add("Data directory:$directory")
        }
    }
    foreach ($extension in @($Manifest.requiredDataExtensions)) {
        $normalizedExtension = ([string]$extension).ToLowerInvariant()
        if (-not @($dataFiles | Where-Object {
                    $_.Name.ToLowerInvariant().EndsWith($normalizedExtension)
                }).Count) {
            $missing.Add("Data asset type:$normalizedExtension")
        }
    }

    if ($Manifest.PSObject.Properties['pilotCatalogSource']) {
        if (-not $RepoRoot) { throw 'RepoRoot é obrigatório para resolver assets dinâmicos do catálogo de pilotos.' }
        $externalFiles = @(Get-RiffshotQaExternalAssetFiles -Manifest $Manifest -RepoRoot $RepoRoot)
    }
    else {
        $externalFiles = @($Manifest.externalAssetFiles | ForEach-Object { ([string]$_).Replace('\','/') })
    }
    foreach ($relative in $externalFiles) {
        $full = Join-Path $assetRoot ([string]$relative).Replace('/', '\')
        if (-not (Test-Path -LiteralPath $full -PathType Leaf)) {
            $missing.Add("external:$relative")
        }
    }

    $duplicateAudit = [System.Collections.Generic.List[object]]::new()
    $suffixes = @($Manifest.redundantDataFileSuffixes | ForEach-Object { ([string]$_).ToLowerInvariant() })
    $dataFileByPath = @{}
    foreach ($dataFile in $dataFiles) {
        $dataFileByPath[$dataFile.FullName.ToLowerInvariant()] = $dataFile
    }
    foreach ($file in $dataFiles) {
        $suffix = $suffixes | Where-Object { $file.Name.ToLowerInvariant().EndsWith($_) } | Select-Object -First 1
        if (-not $suffix) { continue }
        $original = $file.FullName.Substring(0, $file.FullName.Length - $suffix.Length)
        $originalKey = $original.ToLowerInvariant()
        if (-not $dataFileByPath.ContainsKey($originalKey)) {
            $missing.Add("unverified redundant Data file:$($file.FullName.Substring($dataRoot.Length + 1)) (original absent)")
            continue
        }
        $originalFile = $dataFileByPath[$originalKey]
        $same = $originalFile.Length -eq $file.Length
        if ($same) {
            $same = (Get-FileHash -LiteralPath $original -Algorithm SHA256).Hash -eq
                (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash
        }
        if (-not $same) {
            $missing.Add("unverified redundant Data file:$($file.FullName.Substring($dataRoot.Length + 1)) (not byte-identical)")
        }
        else {
            $duplicateAudit.Add([pscustomobject]@{
                Path = $file.FullName.Substring($dataRoot.Length + 1)
                Bytes = $file.Length
                Sha256Verified = $true
            })
        }
    }

    $fontResults = [System.Collections.Generic.List[object]]::new()
    if (@($Manifest.systemFonts).Count -gt 0) {
        try {
            Add-Type -AssemblyName System.Drawing
            $installedFonts = New-Object System.Drawing.Text.InstalledFontCollection
            $fontNames = @($installedFonts.Families | ForEach-Object { $_.Name })
            foreach ($font in @($Manifest.systemFonts)) {
                $available = @($fontNames | Where-Object {
                    [string]::Equals($_, [string]$font, [StringComparison]::OrdinalIgnoreCase)
                }).Count -gt 0
                $fontResults.Add([pscustomobject]@{ Name = [string]$font; Available = $available; Source = 'Windows installed fonts' })
                if (-not $available) { $missing.Add("Windows font:$font") }
            }
            $installedFonts.Dispose()
        }
        catch {
            $missing.Add("Windows font inventory unavailable:$($_.Exception.Message)")
        }
    }

    $externalAssetBytes = [int64]0
    foreach ($relative in $externalFiles) {
        $assetPath = Join-Path $assetRoot ([string]$relative).Replace('/', '\')
        if (Test-Path -LiteralPath $assetPath -PathType Leaf) {
            $externalAssetBytes += (Get-Item -LiteralPath $assetPath -ErrorAction Stop).Length
        }
    }
    $dataBytes = [int64](($dataFiles | Measure-Object -Property Length -Sum).Sum)
    $redundantDataBytes = [int64]0
    if ($duplicateAudit.Count -gt 0) {
        $redundantDataBytes = [int64](($duplicateAudit | Measure-Object -Property Bytes -Sum).Sum)
    }
    $summary = [pscustomobject]@{
        Valid = ($missing.Count -eq 0)
        RuntimeFilesChecked = $runtimeFiles.Count
        DataFilesChecked = $dataFiles.Count
        DataBytes = $dataBytes
        RequiredDataDirectories = @($Manifest.requiredDataDirectories)
        DataExtensionsFound = @($Manifest.requiredDataExtensions | ForEach-Object {
            $ext = ([string]$_).ToLowerInvariant()
            [pscustomobject]@{
                Extension = $ext
                Count = @($dataFiles | Where-Object { $_.Name.ToLowerInvariant().EndsWith($ext) }).Count
            }
        })
        ExternalAssetCount = $externalFiles.Count
        ExternalAssetBytes = $externalAssetBytes
        SystemFonts = @($fontResults)
        VerifiedRedundantDataFileCount = $duplicateAudit.Count
        RedundantDataBytesOmitted = $redundantDataBytes
        DuplicateVerification = 'SHA-256 idêntico ao arquivo original; omitido da cópia do sandbox'
        Missing = @($missing)
    }

    return [pscustomobject]@{
        Valid = ($missing.Count -eq 0)
        RuntimeSource = $runtime
        ExternalAssetRoot = $assetRoot
        ExternalAssetRuntimeLookupPrefix = ([string]$Manifest.externalAssetRuntimeLookupPrefix).Replace('/','\')
        RuntimeFilesChecked = $runtimeFiles.Count
        DataFilesChecked = $dataFiles.Count
        DataBytes = $dataBytes
        ExternalAssetFiles = $externalFiles
        ExternalAssetCount = $externalFiles.Count
        ExternalAssetBytes = $externalAssetBytes
        SystemFonts = @($fontResults)
        VerifiedRedundantDataFiles = @($duplicateAudit)
        RedundantDataBytesOmitted = $redundantDataBytes
        Missing = @($missing)
        ReportSummary = $summary
    }
}

function Get-RiffshotQaStartupLogStatus {
    [CmdletBinding()]
    param([AllowEmptyString()][string] $LogText)

    $missingDependency = [regex]::Match(
        $LogText,
        '(?im)(?:Error:\s*)?Unable to open\s+(?<path>[^\r\n]+)')
    $initializationSeen = $LogText -match '(?im)^\s*game init menu\s*$'
    return [pscustomobject]@{
        Passed = ($initializationSeen -and -not $missingDependency.Success)
        InitializationMarkerObserved = $initializationSeen
        SharedDependencyFailure = $missingDependency.Success
        MissingDependencyPath = if ($missingDependency.Success) {
            $missingDependency.Groups['path'].Value.Trim()
        } else { $null }
    }
}

function Read-RiffshotQaAppLog {
    [CmdletBinding()]
    param([Parameter(Mandatory = $true)][string] $LogPath)

    # The native logger opens the file for each append. The reader must share writes.
    try {
        $stream = [IO.FileStream]::new($LogPath, [IO.FileMode]::Open,
            [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
    }
    catch [IO.FileNotFoundException] { return '' }
    catch [IO.DirectoryNotFoundException] { return '' }
    catch [IO.IOException] {
        if (($_.Exception.HResult -band 0xffff) -in 32, 33) { return '' }
        throw
    }

    try {
        $reader = [IO.StreamReader]::new($stream, [Text.Encoding]::UTF8, $true)
        try { return $reader.ReadToEnd() }
        finally { $reader.Dispose() }
    }
    finally { $stream.Dispose() }
}

function Wait-RiffshotQaInitializationSmoke {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][Diagnostics.Process] $Process,
        [Parameter(Mandatory = $true)][string] $WorkingDirectory,
        [Parameter(Mandatory = $true)][string] $LogPath,
        [Parameter(Mandatory = $true)][string] $ExpectedMainMenuAsset,
        [Parameter(Mandatory = $true)][int] $ExpectedWidth,
        [Parameter(Mandatory = $true)][int] $ExpectedHeight,
        [ValidateRange(1, 300)][int] $TimeoutSeconds = 45,
        [ValidateRange(250, 10000)][int] $StableMilliseconds = 1500
    )

    $workingRoot = [IO.Path]::GetFullPath($WorkingDirectory)
    $assetPath = [IO.Path]::GetFullPath($ExpectedMainMenuAsset)
    if (-not (Test-Path -LiteralPath $assetPath -PathType Leaf)) {
        throw "Smoke de inicialização falhou por dependência compartilhada ausente: '$assetPath' não existe (WorkingDirectory='$workingRoot')."
    }

    $deadline = [DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    $stableHandle = [IntPtr]::Zero
    $stableSince = [DateTime]::UtcNow
    $lastLogStatus = Get-RiffshotQaStartupLogStatus -LogText ''
    $lastWindow = $null

    do {
        $Process.Refresh()
        if ($Process.HasExited) {
            $exitCode = $Process.ExitCode
            $logText = if (Test-Path -LiteralPath $LogPath -PathType Leaf) {
                (Read-RiffshotQaAppLog -LogPath $LogPath)
            } else { '' }
            $lastLogStatus = Get-RiffshotQaStartupLogStatus -LogText $logText
            if ($lastLogStatus.SharedDependencyFailure) {
                throw "Smoke de inicialização falhou por dependência compartilhada: '$($lastLogStatus.MissingDependencyPath)'; processo encerrou (exit=$exitCode)."
            }
            throw "Smoke de inicialização falhou: processo encerrou antes do menu (exit=$exitCode; marker=$($lastLogStatus.InitializationMarkerObserved))."
        }

        $logText = if (Test-Path -LiteralPath $LogPath -PathType Leaf) {
            (Read-RiffshotQaAppLog -LogPath $LogPath)
        } else { '' }
        $lastLogStatus = Get-RiffshotQaStartupLogStatus -LogText $logText
        if ($lastLogStatus.SharedDependencyFailure) {
            throw "Smoke de inicialização falhou por dependência compartilhada: '$($lastLogStatus.MissingDependencyPath)'."
        }

        if ($lastLogStatus.InitializationMarkerObserved) {
            try {
                $lastWindow = Get-RiffshotWindowInfo -ProcessId $Process.Id
                $windowValid = $lastWindow.IsVisible -and -not $lastWindow.IsMinimized -and
                    $lastWindow.Width -eq $ExpectedWidth -and $lastWindow.Height -eq $ExpectedHeight
            }
            catch {
                $windowValid = $false
                $lastWindow = $null
            }

            if ($windowValid) {
                if ($stableHandle -ne $lastWindow.Handle) {
                    $stableHandle = $lastWindow.Handle
                    $stableSince = [DateTime]::UtcNow
                }
                elseif (([DateTime]::UtcNow - $stableSince).TotalMilliseconds -ge $StableMilliseconds) {
                    return [pscustomobject]@{
                        Passed = $true
                        ProcessId = $Process.Id
                        WorkingDirectory = $workingRoot
                        MainMenuAssetPath = $assetPath
                        InitializationMarkerObserved = $true
                        StableMilliseconds = $StableMilliseconds
                        Window = $lastWindow
                    }
                }
            }
            else {
                $stableHandle = [IntPtr]::Zero
            }
        }
        Start-Sleep -Milliseconds 150
    } while ([DateTime]::UtcNow -lt $deadline)

    throw ("Smoke de inicialização excedeu ${TimeoutSeconds}s; PID=$($Process.Id), " +
        "menuMarker=$($lastLogStatus.InitializationMarkerObserved), " +
        "janela=$($lastWindow.HandleHex), viewport=$($lastWindow.Width)x$($lastWindow.Height), " +
        "esperado=${ExpectedWidth}x${ExpectedHeight}, WorkingDirectory='$workingRoot'.")
}

function Add-RiffshotQaBlockedDependents {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $Label,
        [Parameter(Mandatory = $true)][ValidateRange(1, 20)][int] $SampleCount,
        [Parameter(Mandatory = $true)][string] $Reason,
        [string] $BlockedBy = "$Label smoke test de inicialização",
        [Parameter(Mandatory = $true)][AllowEmptyCollection()][System.Collections.Generic.List[object]] $Results
    )

    $blockedNames = [System.Collections.Generic.List[string]]::new()
    $blockedNames.Add("$Label navegação/corrida")
    for ($sample = 1; $sample -le $SampleCount; $sample++) {
        $blockedNames.Add("$Label-sample-$sample benchmark")
    }
    $blockedNames.Add("$Label conclusão/perfil")
    foreach ($name in $blockedNames) {
        $Results.Add([pscustomobject]@{
            Name = $name
            Status = 'BLOCKED'
            StartedUtc = [DateTime]::UtcNow.ToString('o')
            DurationMs = 0
            Message = $Reason
            Data = [pscustomobject]@{ BlockedBy = $BlockedBy }
        })
    }
}

function New-RiffshotQaSandbox {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $RuntimeSource,
        [Parameter(Mandatory = $true)][string] $ExternalAssetRoot,
        [Parameter(Mandatory = $true)][string[]] $ExternalAssetFiles,
        [Parameter(Mandatory = $true)][string] $ExternalAssetRuntimeLookupPrefix,
        [string[]] $RedundantDataFilePaths = @(),
        [Parameter(Mandatory = $true)][string] $SandboxRoot,
        [Parameter(Mandatory = $true)][string] $Name
    )

    $source = [IO.Path]::GetFullPath((Resolve-Path -LiteralPath $RuntimeSource -ErrorAction Stop).Path)
    $assetSource = [IO.Path]::GetFullPath((Resolve-Path -LiteralPath $ExternalAssetRoot -ErrorAction Stop).Path)
    $root = [IO.Path]::GetFullPath($SandboxRoot)
    $destination = [IO.Path]::GetFullPath((Join-Path $root $Name))
    $appPath = Join-Path $destination 'payload\stage\bin'
    if ([IO.Path]::IsPathRooted($ExternalAssetRuntimeLookupPrefix)) {
        throw "Prefix de assets do runtime precisa ser relativo ao diretório de trabalho: $ExternalAssetRuntimeLookupPrefix"
    }
    $runtimeAssetRoot = [IO.Path]::GetFullPath((Join-Path $appPath $ExternalAssetRuntimeLookupPrefix))
    $sandboxPrefix = $destination.TrimEnd('\') + '\'
    if (-not $runtimeAssetRoot.StartsWith($sandboxPrefix, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Prefix de assets do runtime escapa do sandbox: $runtimeAssetRoot"
    }
    $exe = Join-Path $source 'RRR3d.exe'

    if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) {
        throw "Runtime sem RRR3d.exe: $source"
    }
    if ([string]::Equals($source, $destination, [StringComparison]::OrdinalIgnoreCase) -or
        $destination.StartsWith($source.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) {
        throw 'O destino do sandbox não pode ser igual ou descendente do runtime de origem.'
    }
    if (Test-Path -LiteralPath $destination) {
        throw "O sandbox já existe; não será sobrescrito: $destination"
    }

    $reparsePoint = Get-ChildItem -LiteralPath $source -Force -Recurse -ErrorAction Stop |
        Where-Object { ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0 } |
        Select-Object -First 1
    if ($reparsePoint) {
        throw "Runtime contém link/reparse point; cópia cancelada para preservar isolamento: $($reparsePoint.FullName)"
    }

    $redundantSet = @{}
    foreach ($relative in $RedundantDataFilePaths) {
        $redundantSet[([string]$relative).Replace('/','\').ToLowerInvariant()] = $true
    }

    [void][IO.Directory]::CreateDirectory($appPath)
    try {
        foreach ($item in Get-ChildItem -LiteralPath $source -Force -ErrorAction Stop) {
            if ($item.PSIsContainer -and $item.Name -ieq 'Profile') { continue }
            if (-not $item.PSIsContainer -and $item.Name -ieq 'appLog.txt') { continue }
            if (-not $item.PSIsContainer -and $item.Extension -ieq '.local') { continue }
            if ($item.PSIsContainer -and $item.Name -ieq 'Data') {
                [void][IO.Directory]::CreateDirectory((Join-Path $appPath 'Data'))
                foreach ($dataItem in Get-ChildItem -LiteralPath $item.FullName -Force -Recurse -ErrorAction Stop) {
                    $relative = $dataItem.FullName.Substring($item.FullName.Length).TrimStart('\')
                    $target = Join-Path (Join-Path $appPath 'Data') $relative
                    if ($dataItem.PSIsContainer) {
                        [void][IO.Directory]::CreateDirectory($target)
                    }
                    elseif (-not $redundantSet.ContainsKey($relative.ToLowerInvariant())) {
                        [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($target))
                        Copy-Item -LiteralPath $dataItem.FullName -Destination $target -Force -ErrorAction Stop
                    }
                }
            }
            else {
                Copy-Item -LiteralPath $item.FullName -Destination $appPath -Recurse -Force -ErrorAction Stop
            }
        }

        foreach ($relative in $ExternalAssetFiles) {
            $normalized = ([string]$relative).Replace('/','\')
            if ([IO.Path]::IsPathRooted($normalized) -or $normalized -match '(^|\\)\.\.(?:\\|$)') {
                throw "Caminho externo inseguro: $normalized"
            }
            $from = Join-Path $assetSource $normalized
            if (-not (Test-Path -LiteralPath $from -PathType Leaf)) {
                throw "Asset externo ausente: $from"
            }
            $to = Join-Path $runtimeAssetRoot $normalized
            [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($to))
            Copy-Item -LiteralPath $from -Destination $to -Force -ErrorAction Stop
        }
    }
    catch {
        throw "Falha ao copiar runtime para sandbox '$destination': $($_.Exception.Message)"
    }

    if (-not (Test-Path -LiteralPath (Join-Path $appPath 'RRR3d.exe') -PathType Leaf)) {
        throw "Cópia do sandbox incompleta: $destination"
    }
    foreach ($relative in $ExternalAssetFiles) {
        $staged = Join-Path $runtimeAssetRoot ([string]$relative).Replace('/','\')
        if (-not (Test-Path -LiteralPath $staged -PathType Leaf)) {
            throw "Asset não foi staged no layout esperado: $staged"
        }
    }

    return [pscustomobject]@{
        Source = $source
        Root = $destination
        Path = $appPath
        Executable = Join-Path $appPath 'RRR3d.exe'
        AssetPath = $runtimeAssetRoot
        ExternalAssetRuntimeLookupPrefix = $ExternalAssetRuntimeLookupPrefix
        ProfileDirectory = Join-Path $appPath 'Profile'
        ExternalAssetCount = $ExternalAssetFiles.Count
        RedundantDataFileCountOmitted = $RedundantDataFilePaths.Count
    }
}

function Wait-RiffshotOwnedProcess {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][Diagnostics.Process] $Process,
        [Parameter(Mandatory = $true)][ValidateRange(1, 86400)][int] $TimeoutSeconds,
        [ValidateRange(1, 60)][int] $KillWaitSeconds = 10
    )

    if ($Process.WaitForExit($TimeoutSeconds * 1000)) {
        return [pscustomobject]@{ Exited = $true; TimedOut = $false; ExitCode = $Process.ExitCode; ProcessId = $Process.Id }
    }

    try {
        $Process.Kill()
        $exitedAfterKill = $Process.WaitForExit($KillWaitSeconds * 1000)
    }
    catch {
        throw "Timeout e falha ao encerrar somente o processo próprio PID $($Process.Id): $($_.Exception.Message)"
    }

    if (-not $exitedAfterKill) {
        throw "PID próprio $($Process.Id) não terminou após Kill e grace period de ${KillWaitSeconds}s."
    }
    return [pscustomobject]@{ Exited = $true; TimedOut = $true; ExitCode = $null; ProcessId = $Process.Id }
}

function Stop-RiffshotOwnedGame {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][Diagnostics.Process] $Process,
        [Parameter(Mandatory = $true)][string] $SandboxPath,
        [ValidateRange(1, 300)][int] $GracefulTimeoutSeconds = 12
    )

    $sandbox = [IO.Path]::GetFullPath($SandboxPath).TrimEnd('\') + '\'
    $expectedExe = [IO.Path]::GetFullPath((Join-Path $sandbox 'RRR3d.exe'))
    $process.Refresh()
    if ($process.HasExited) { return 'already-exited' }

    $systemProcess = Get-CimInstance Win32_Process -Filter "ProcessId = $($Process.Id)" -ErrorAction Stop
    if (-not $systemProcess.ExecutablePath -or
        -not [string]::Equals([IO.Path]::GetFullPath($systemProcess.ExecutablePath),
            $expectedExe, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Recusa de encerramento: PID $($Process.Id) não aponta para o executável próprio do sandbox."
    }

    [void]$Process.CloseMainWindow()
    if ($Process.WaitForExit($GracefulTimeoutSeconds * 1000)) {
        return 'closed-gracefully'
    }

    $systemProcess = Get-CimInstance Win32_Process -Filter "ProcessId = $($Process.Id)" -ErrorAction Stop
    if (-not $systemProcess.ExecutablePath -or
        -not [string]::Equals([IO.Path]::GetFullPath($systemProcess.ExecutablePath),
            $expectedExe, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Recusa de force-close: a identidade do PID $($Process.Id) mudou durante o timeout."
    }
    $Process.Kill()
    if (-not $Process.WaitForExit(10000)) {
        throw "O processo do sandbox PID $($Process.Id) não encerrou após fechamento seguro e fallback."
    }
    return 'closed-after-timeout'
}

function Get-RiffshotPresentMonSummary {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $CsvPath,
        [int] $ProcessId = 0
    )

    if (-not (Test-Path -LiteralPath $CsvPath -PathType Leaf)) {
        throw "CSV do PresentMon não encontrado: $CsvPath"
    }

    $rows = @(Import-Csv -LiteralPath $CsvPath -ErrorAction Stop)
    if ($rows.Count -eq 0) {
        throw 'CSV do PresentMon não contém frames.'
    }

    $properties = @($rows[0].PSObject.Properties.Name)
    $frameColumn = if ($properties -contains 'msBetweenDisplayChange') {
        'msBetweenDisplayChange'
    }
    elseif ($properties -contains 'msBetweenPresents') {
        'msBetweenPresents'
    }
    else {
        throw 'CSV sem msBetweenDisplayChange ou msBetweenPresents.'
    }

    if ($properties -contains 'ProcessID' -and $ProcessId -gt 0) {
        $rows = @($rows | Where-Object {
            $parsedPid = 0
            [int]::TryParse([string]$_.ProcessID, [ref]$parsedPid) -and $parsedPid -eq $ProcessId
        })
    }
    if ($rows.Count -eq 0) {
        throw "CSV não contém amostras para o PID $ProcessId."
    }

    $allFrameTimes = [System.Collections.Generic.List[double]]::new()
    $dropped = 0
    foreach ($row in $rows) {
        if ($properties -contains 'Dropped' -and [string]$row.Dropped -match '^(1|true|yes)$') {
            $dropped++
            continue
        }

        $value = 0.0
        if ([double]::TryParse([string]$row.$frameColumn,
                [Globalization.NumberStyles]::Float,
                [Globalization.CultureInfo]::InvariantCulture,
                [ref]$value) -and $value -gt 0 -and $value -lt 10000) {
            $allFrameTimes.Add($value)
        }
    }

    if ($allFrameTimes.Count -eq 0) {
        throw 'Nenhum intervalo de frame válido no CSV do PresentMon.'
    }

    $sorted = @($allFrameTimes | Sort-Object)
    $sum = ($sorted | Measure-Object -Sum).Sum
    $tailCount = [math]::Max(1, [math]::Ceiling($sorted.Count * 0.01))
    $tail = @($sorted | Select-Object -Last $tailCount)
    $tailMean = ($tail | Measure-Object -Average).Average
    $p95Index = [math]::Max(0, [math]::Ceiling($sorted.Count * 0.95) - 1)
    $p99Index = [math]::Max(0, [math]::Ceiling($sorted.Count * 0.99) - 1)

    return [pscustomobject]@{
        ProcessId = $ProcessId
        FrameCount = $sorted.Count
        DroppedFrames = $dropped
        AverageFps = [math]::Round(1000.0 * $sorted.Count / $sum, 3)
        MeanFrameTimeMs = [math]::Round($sum / $sorted.Count, 4)
        P50FrameTimeMs = [math]::Round(($sorted | Select-Object -Skip ([math]::Floor($sorted.Count / 2)) -First 1), 4)
        P95FrameTimeMs = [math]::Round($sorted[$p95Index], 4)
        P99FrameTimeMs = [math]::Round($sorted[$p99Index], 4)
        OnePercentLowFps = [math]::Round(1000.0 / $tailMean, 3)
        WorstFrameTimeMs = [math]::Round($sorted[-1], 4)
        SourceColumn = $frameColumn
    }
}

function Test-RiffshotProfileArtifact {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $Path,
        [switch] $RequireExisting,
        [string] $ExpectedDifficulty
    )

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        if ($RequireExisting) {
            throw "Perfil esperado após o fluxo de salvamento não existe: $Path"
        }
        return [pscustomobject]@{ Status = 'EXPECTED-ABSENT'; Path = $Path; Difficulty = $null }
    }

    try {
        [xml]$profile = Get-Content -LiteralPath $Path -Raw -ErrorAction Stop
    }
    catch {
        throw "XML do perfil inválido: $($_.Exception.Message)"
    }
    if ($profile.DocumentElement.Name -ne 'profile') {
        throw "Raiz inesperada no perfil: '$($profile.DocumentElement.Name)' (esperado 'profile')."
    }

    # O nome "dfficulty" está grafado assim no formato legado do jogo.
    $difficultyNode = $profile.SelectSingleNode('/profile/dfficulty')
    if ($ExpectedDifficulty -and
        (-not $difficultyNode -or $difficultyNode.InnerText -ne $ExpectedDifficulty)) {
        throw "Dificuldade do perfil difere do esperado '$ExpectedDifficulty'."
    }

    return [pscustomobject]@{
        Status = 'PRESENT'
        Path = $Path
        Difficulty = if ($difficultyNode) { $difficultyNode.InnerText } else { $null }
    }
}

function Set-RiffshotQaResolution {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][string] $UserXmlPath,
        [Parameter(Mandatory = $true)][ValidateRange(320, 16384)][int] $Width,
        [Parameter(Mandatory = $true)][ValidateRange(200, 16384)][int] $Height
    )

    [xml]$config = Get-Content -LiteralPath $UserXmlPath -Raw -ErrorAction Stop
    $node = $config.SelectSingleNode('//resolution')
    if (-not $node) { throw "user.xml sem nó <resolution>: $UserXmlPath" }
    $node.InnerText = "$Width $Height"
    $settings = New-Object System.Xml.XmlWriterSettings
    $settings.Encoding = New-Object System.Text.UTF8Encoding($false)
    $settings.Indent = $false
    $writer = [System.Xml.XmlWriter]::Create($UserXmlPath, $settings)
    try { $config.Save($writer) }
    finally { $writer.Dispose() }

    [xml]$verified = Get-Content -LiteralPath $UserXmlPath -Raw -ErrorAction Stop
    $actual = $verified.SelectSingleNode('//resolution').InnerText.Trim()
    if ($actual -ne "$Width $Height") {
        throw "Resolução no sandbox divergiu após gravar: '$actual'."
    }
    return $actual
}

function Start-RiffshotQaTelemetryJob {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [Parameter(Mandatory = $true)][ValidateRange(1, 3600)][int] $DurationSeconds
    )

    return Start-Job -ArgumentList $ProcessId, $DurationSeconds -ScriptBlock {
        param([int]$TargetPid, [int]$Seconds)
        $ErrorActionPreference = 'Continue'
        $gpuPaths = @()
        try {
            $gpuPaths += (Get-Counter -ListSet 'GPU Engine' -ErrorAction Stop).PathsWithInstances |
                Where-Object { $_ -like "*pid_${TargetPid}_*" -and $_ -like '*engtype_3D*Utilization Percentage' }
        } catch {}
        try {
            $gpuPaths += (Get-Counter -ListSet 'GPU Process Memory' -ErrorAction Stop).PathsWithInstances |
                Where-Object {
                    $_ -like "*pid_${TargetPid}_*" -and
                    ($_ -like '*Dedicated Usage' -or $_ -like '*Shared Usage' -or $_ -like '*Total Committed')
                }
        } catch {}
        $gpuPaths = @($gpuPaths | Select-Object -Unique)
        $previousProcess = Get-Process -Id $TargetPid -ErrorAction Stop
        $previousCpu = $previousProcess.CPU
        $previousTime = [DateTime]::UtcNow
        $deadline = $previousTime.AddSeconds($Seconds)

        while ([DateTime]::UtcNow -lt $deadline) {
            $now = [DateTime]::UtcNow
            try {
                $process = Get-Process -Id $TargetPid -ErrorAction Stop
                $elapsed = [math]::Max(0.001, ($now - $previousTime).TotalSeconds)
                $cpu = (($process.CPU - $previousCpu) * 100.0 / $elapsed / [Environment]::ProcessorCount)
                $ram = [int64]$process.WorkingSet64
                $previousCpu = $process.CPU
                $previousTime = $now
            } catch {
                $cpu = $null
                $ram = $null
            }

            $gpu3d = $null
            $vramDedicated = $null
            $vramShared = $null
            $vramCommitted = $null
            if ($gpuPaths.Count -gt 0) {
                try {
                    $samples = (Get-Counter -Counter $gpuPaths -MaxSamples 1 -ErrorAction Stop).CounterSamples
                    $threeD = @($samples | Where-Object { $_.Path -like '*engtype_3d*' } | ForEach-Object { $_.CookedValue })
                    if ($threeD.Count -gt 0) { $gpu3d = [math]::Round(($threeD | Measure-Object -Average).Average, 2) }
                    $dedicated = @($samples | Where-Object { $_.Path -like '*Dedicated Usage' } | ForEach-Object { $_.CookedValue })
                    $shared = @($samples | Where-Object { $_.Path -like '*Shared Usage' } | ForEach-Object { $_.CookedValue })
                    $committed = @($samples | Where-Object { $_.Path -like '*Total Committed' } | ForEach-Object { $_.CookedValue })
                    if ($dedicated.Count -gt 0) { $vramDedicated = [int64](($dedicated | Measure-Object -Sum).Sum) }
                    if ($shared.Count -gt 0) { $vramShared = [int64](($shared | Measure-Object -Sum).Sum) }
                    if ($committed.Count -gt 0) { $vramCommitted = [int64](($committed | Measure-Object -Sum).Sum) }
                } catch {}
            }
            [pscustomobject]@{
                TimestampUtc = $now.ToString('o')
                ProcessId = $TargetPid
                CpuPercent = $cpu
                RamBytes = $ram
                Gpu3dPercent = $gpu3d
                VramDedicatedBytes = $vramDedicated
                VramSharedBytes = $vramShared
                VramCommittedBytes = $vramCommitted
            }
            Start-Sleep -Milliseconds 900
        }
    }
}

function Complete-RiffshotQaTelemetryJob {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][System.Management.Automation.Job] $Job,
        [Parameter(Mandatory = $true)][string] $CsvPath,
        [Parameter(Mandatory = $true)][ValidateRange(1, 3600)][int] $DurationSeconds,
        [ValidateRange(1, 120)][int] $GraceSeconds = 20
    )

    try {
        $completed = Wait-Job -Job $Job -Timeout ($DurationSeconds + $GraceSeconds)
        if (-not $completed) {
            Stop-Job -Job $Job -ErrorAction SilentlyContinue
            throw "Telemetria excedeu timeout de $($DurationSeconds + $GraceSeconds)s."
        }
        $samples = @(Receive-Job -Job $Job -ErrorAction Stop)
        if ($samples.Count -eq 0) { throw 'Telemetria terminou sem amostras.' }
        $parent = [IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($CsvPath))
        [void][IO.Directory]::CreateDirectory($parent)
        $samples | Export-Csv -LiteralPath $CsvPath -NoTypeInformation -Encoding UTF8
        return [pscustomobject]@{
            Path = [IO.Path]::GetFullPath($CsvPath)
            Samples = $samples.Count
            Gpu3dSamples = @($samples | Where-Object { $null -ne $_.Gpu3dPercent }).Count
            MemorySamples = @($samples | Where-Object { $null -ne $_.RamBytes }).Count
        }
    }
    finally {
        Remove-Job -Job $Job -Force -ErrorAction SilentlyContinue
    }
}

function Get-RiffshotGpuCounterPaths {
    [CmdletBinding()]
    param([Parameter(Mandatory = $true)][int] $ProcessId)

    $paths = [System.Collections.Generic.List[string]]::new()
    try {
        $engineSet = Get-Counter -ListSet 'GPU Engine' -ErrorAction Stop
        foreach ($path in $engineSet.PathsWithInstances) {
            if ($path -like "*pid_${ProcessId}_*" -and
                $path -like '*engtype_3D*Utilization Percentage') {
                $paths.Add($path)
            }
        }
    }
    catch {
        # GPU telemetry is optional on machines where the Windows counter set is unavailable.
    }

    try {
        $memorySet = Get-Counter -ListSet 'GPU Process Memory' -ErrorAction Stop
        foreach ($path in $memorySet.PathsWithInstances) {
            if ($path -like "*pid_${ProcessId}_*" -and
                ($path -like '*Dedicated Usage' -or
                 $path -like '*Shared Usage' -or
                 $path -like '*Total Committed')) {
                $paths.Add($path)
            }
        }
    }
    catch {
        # Keep the remaining CPU/RAM samples even when GPU memory counters are absent.
    }

    return @($paths | Select-Object -Unique)
}

function Initialize-RiffshotQaNativeMethods {
    if ('RiffshotQaNative' -as [type]) { return }

    Add-Type -TypeDefinition @'
using System;
using System.Text;
using System.Runtime.InteropServices;

public static class RiffshotQaNative
{
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT { public int Left, Top, Right, Bottom; }

    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll", SetLastError=true)]
    public static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint processId);
    [DllImport("user32.dll")] public static extern bool IsWindow(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr hwnd);
    [DllImport("user32.dll", SetLastError=true)]
    public static extern bool GetWindowRect(IntPtr hwnd, out RECT rect);
    [DllImport("user32.dll", SetLastError=true)]
    public static extern bool GetClientRect(IntPtr hwnd, out RECT rect);
    [DllImport("user32.dll", SetLastError=true)]
    public static extern bool ClientToScreen(IntPtr hwnd, ref POINT point);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)]
    public static extern int GetWindowText(IntPtr hwnd, StringBuilder text, int maxCount);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)]
    public static extern int GetClassName(IntPtr hwnd, StringBuilder className, int maxCount);
    [StructLayout(LayoutKind.Sequential)]
    public struct POINT { public int X, Y; }
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hwnd, int command);
    [DllImport("user32.dll")] public static extern bool BringWindowToTop(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern IntPtr SetActiveWindow(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern IntPtr SetFocus(IntPtr hwnd);
    [DllImport("user32.dll", SetLastError=true)]
    public static extern bool AttachThreadInput(uint attach, uint attachTo, bool attachState);
    [DllImport("kernel32.dll")] public static extern uint GetCurrentThreadId();
    [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
    [DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra);
    [DllImport("user32.dll")] public static extern void mouse_event(uint flags, uint dx, uint dy, uint data, UIntPtr extra);
}
'@
}

function Get-RiffshotNativeWindowDetails {
    param([IntPtr] $Handle)

    Initialize-RiffshotQaNativeMethods
    if ($Handle -eq [IntPtr]::Zero) {
        return [pscustomobject]@{
            Handle = [IntPtr]::Zero
            HandleHex = '0x0'
            IsWindow = $false
            IsVisible = $false
            IsMinimized = $false
            Title = ''
            ClassName = ''
            ThreadId = 0
            ProcessId = 0
            Width = 0
            Height = 0
        }
    }

    [uint32]$ownerPid = 0
    $threadId = [RiffshotQaNative]::GetWindowThreadProcessId($Handle, [ref]$ownerPid)
    $title = New-Object Text.StringBuilder 512
    $className = New-Object Text.StringBuilder 256
    [void][RiffshotQaNative]::GetWindowText($Handle, $title, $title.Capacity)
    [void][RiffshotQaNative]::GetClassName($Handle, $className, $className.Capacity)
    $rect = New-Object RiffshotQaNative+RECT
    $width = 0
    $height = 0
    if ([RiffshotQaNative]::GetClientRect($Handle, [ref]$rect)) {
        $width = $rect.Right - $rect.Left
        $height = $rect.Bottom - $rect.Top
    }

    return [pscustomobject]@{
        Handle = $Handle
        HandleHex = ('0x{0:X}' -f $Handle.ToInt64())
        IsWindow = [RiffshotQaNative]::IsWindow($Handle)
        IsVisible = [RiffshotQaNative]::IsWindowVisible($Handle)
        IsMinimized = [RiffshotQaNative]::IsIconic($Handle)
        Title = $title.ToString()
        ClassName = $className.ToString()
        ThreadId = [uint32]$threadId
        ProcessId = [uint32]$ownerPid
        Width = $width
        Height = $height
    }
}

function Get-RiffshotWindowsRaceStartupCapability {
    [CmdletBinding()]
    param([Parameter(Mandatory = $true)][string] $GameModeSourcePath)

    $source = Get-Content -LiteralPath $GameModeSourcePath -Raw -ErrorAction Stop
    $methodGuarded = $source -match '(?s)#ifndef\s+_WIN32(?:(?!#endif).)*?void\s+GameMode::AutoRace\s*\(\s*\)'
    $callGuarded = $source -match '(?s)#ifndef\s+_WIN32(?:(?!#endif).)*?AutoRace\s*\(\s*\)\s*;'
    $windowsAvailable = -not ($methodGuarded -and $callGuarded)

    return [pscustomobject]@{
        DirectRaceStartupOnWindows = $windowsAvailable
        StartupMode = if ($windowsAvailable) { 'direct' } else { 'menu' }
        GuardedDefinition = $methodGuarded
        GuardedCall = $callGuarded
        Reason = if ($windowsAvailable) {
            'AutoRace tem um caminho compilado e chamado no Windows.'
        }
        else {
            'GameMode::AutoRace e sua chamada em StartGame ficam sob #ifndef _WIN32; o caminho direto é indisponível no build Windows atual. A alternativa AutoRace existente também injeta moeda/pontos e compra um carro, então a suíte não a habilita nem altera gameplay.'
        }
    }
}

function New-RiffshotWindowFocusDiagnostic {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][object] $Target,
        [Parameter(Mandatory = $true)][object] $Foreground,
        [object[]] $Attempts = @()
    )

    $attemptText = if ($Attempts.Count -gt 0) {
        ($Attempts | ForEach-Object { "$($_.Method)=$($_.Result)" }) -join '; '
    }
    else {
        'nenhuma tentativa nativa'
    }
    $targetHandleHex = if ($Target.PSObject.Properties['HandleHex']) {
        $Target.HandleHex
    }
    else {
        '0x{0:X}' -f ([IntPtr]$Target.Handle).ToInt64()
    }
    $foregroundHandleHex = if ($Foreground.PSObject.Properties['HandleHex']) {
        $Foreground.HandleHex
    }
    else {
        '0x{0:X}' -f ([IntPtr]$Foreground.Handle).ToInt64()
    }

    return ("foco não adquirido; target PID={0} HWND={1} title='{2}' class='{3}' " +
        "visible={4} minimized={5} size={6}x{7} thread={8}; foreground PID={9} HWND={10} " +
        "title='{11}' class='{12}' thread={13}; attempts=[{14}]") -f
        $Target.ProcessId, $targetHandleHex, $Target.Title, $Target.ClassName,
        $Target.IsVisible, $Target.IsMinimized, $Target.Width, $Target.Height, $Target.ThreadId,
        $Foreground.ProcessId, $foregroundHandleHex, $Foreground.Title,
        $Foreground.ClassName, $Foreground.ThreadId, $attemptText
}

function Wait-RiffshotWindowReady {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][Diagnostics.Process] $Process,
        [Parameter(Mandatory = $true)][ValidateRange(1, 300)][int] $TimeoutSeconds,
        [ValidateRange(100, 5000)][int] $StableMilliseconds = 500,
        [ValidateRange(1, 16384)][int] $MinimumWidth = 320,
        [ValidateRange(1, 16384)][int] $MinimumHeight = 200,
        [string] $ExpectedExecutablePath
    )

    Initialize-RiffshotQaNativeMethods
    $deadline = [DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    $stableHandle = [IntPtr]::Zero
    $stableSince = [DateTime]::UtcNow
    $last = Get-RiffshotNativeWindowDetails -Handle ([IntPtr]::Zero)
    $lastReason = 'processo ainda não publicou uma HWND principal'

    do {
        $Process.Refresh()
        if ($Process.HasExited) {
            throw "Runtime readiness falhou: processo saiu antes da janela; PID=$($Process.Id), exit=$($Process.ExitCode), último HWND=$($last.HandleHex), motivo=$lastReason."
        }

        $executableIdentityConfirmed = -not $ExpectedExecutablePath
        if ($ExpectedExecutablePath) {
            try {
                $cim = Get-CimInstance Win32_Process -Filter "ProcessId = $($Process.Id)" -ErrorAction Stop
                $actualPath = if ($cim.ExecutablePath) { [IO.Path]::GetFullPath($cim.ExecutablePath) } else { $null }
                $expectedPath = [IO.Path]::GetFullPath($ExpectedExecutablePath)
                if (-not $actualPath -or -not [string]::Equals(
                        $actualPath, $expectedPath, [StringComparison]::OrdinalIgnoreCase)) {
                    throw "Runtime readiness falhou: identidade do executável diverge; PID=$($Process.Id), esperado='$expectedPath', observado='$actualPath'."
                }
                $executableIdentityConfirmed = $true
            }
            catch {
                if ($_.Exception.Message -like 'Runtime readiness falhou:*') { throw }
                $lastReason = "não foi possível confirmar ExecutablePath: $($_.Exception.Message)"
            }
        }

        $handle = $Process.MainWindowHandle
        $last = Get-RiffshotNativeWindowDetails -Handle $handle
        if (-not $executableIdentityConfirmed) {
            $lastReason = "identidade do executável não confirmada: $($lastReason)"
            $stableHandle = [IntPtr]::Zero
        }
        elseif (-not $last.IsWindow) {
            $lastReason = 'HWND ausente ou inválida'
            $stableHandle = [IntPtr]::Zero
        }
        elseif ($last.ProcessId -ne $Process.Id) {
            $lastReason = "HWND pertence ao PID $($last.ProcessId), não ao PID lançado $($Process.Id)"
            $stableHandle = [IntPtr]::Zero
        }
        elseif (-not $last.IsVisible) {
            $lastReason = 'janela ainda não está visível'
            $stableHandle = [IntPtr]::Zero
        }
        elseif ($last.IsMinimized) {
            $lastReason = 'janela está minimizada'
            $stableHandle = [IntPtr]::Zero
        }
        elseif ($last.Width -lt $MinimumWidth -or $last.Height -lt $MinimumHeight) {
            $lastReason = "client area ainda é pequena ($($last.Width)x$($last.Height))"
            $stableHandle = [IntPtr]::Zero
        }
        else {
            $lastReason = 'janela visível, identidade confirmada, aguardando estabilidade'
            if ($stableHandle -ne $handle) {
                $stableHandle = $handle
                $stableSince = [DateTime]::UtcNow
            }
            elseif (([DateTime]::UtcNow - $stableSince).TotalMilliseconds -ge $StableMilliseconds) {
                $origin = New-Object RiffshotQaNative+POINT
                if (-not [RiffshotQaNative]::ClientToScreen($handle, [ref]$origin)) {
                    throw "Runtime readiness falhou: ClientToScreen falhou; PID=$($Process.Id), HWND=$($last.HandleHex)."
                }
                $foreground = Get-RiffshotNativeWindowDetails -Handle ([RiffshotQaNative]::GetForegroundWindow())
                return [pscustomobject]@{
                    ProcessId = $Process.Id
                    Handle = $handle
                    HandleHex = $last.HandleHex
                    ClientX = $origin.X
                    ClientY = $origin.Y
                    Width = $last.Width
                    Height = $last.Height
                    Title = $last.Title
                    ClassName = $last.ClassName
                    ThreadId = $last.ThreadId
                    IsVisible = $last.IsVisible
                    IsMinimized = $last.IsMinimized
                    IsForeground = ($foreground.Handle -eq $handle)
                    Foreground = $foreground
                    ExecutablePath = $ExpectedExecutablePath
                    ReadinessWaitMs = [math]::Round(($TimeoutSeconds * 1000) - (($deadline - [DateTime]::UtcNow).TotalMilliseconds), 1)
                }
            }
        }
        Start-Sleep -Milliseconds 100
    } while ([DateTime]::UtcNow -lt $deadline)

    $foreground = Get-RiffshotNativeWindowDetails -Handle ([RiffshotQaNative]::GetForegroundWindow())
    throw ("Runtime readiness timeout; PID {0}, HWND={1}, title='{2}', class='{3}', " +
        "visible={4}, minimized={5}, client={6}x{7}, foreground PID={8} HWND={9} title='{10}', reason='{11}'.") -f
        $Process.Id, $last.HandleHex, $last.Title, $last.ClassName, $last.IsVisible,
        $last.IsMinimized, $last.Width, $last.Height, $foreground.ProcessId,
        $foreground.HandleHex, $foreground.Title, $lastReason
}

function Get-RiffshotWindowInfo {
    [CmdletBinding()]
    param([Parameter(Mandatory = $true)][int] $ProcessId)

    Initialize-RiffshotQaNativeMethods
    $process = Get-Process -Id $ProcessId -ErrorAction Stop
    $handle = $process.MainWindowHandle
    if ($handle -eq [IntPtr]::Zero) {
        $foreground = Get-RiffshotNativeWindowDetails -Handle ([RiffshotQaNative]::GetForegroundWindow())
        throw "PID $ProcessId ainda não possui HWND principal; processo vivo=$(-not $process.HasExited), foreground PID=$($foreground.ProcessId) HWND=$($foreground.HandleHex) title='$($foreground.Title)'."
    }

    $target = Get-RiffshotNativeWindowDetails -Handle $handle
    if (-not $target.IsWindow -or $target.ProcessId -ne $ProcessId) {
        throw "HWND inválida ou não pertence ao PID esperado; PID=$ProcessId, HWND=$($target.HandleHex), proprietário observado=$($target.ProcessId), IsWindow=$($target.IsWindow)."
    }

    $origin = New-Object RiffshotQaNative+POINT
    if (-not [RiffshotQaNative]::ClientToScreen($handle, [ref]$origin)) {
        throw "ClientToScreen falhou; PID=$ProcessId, HWND=$($target.HandleHex), title='$($target.Title)'."
    }
    $foreground = Get-RiffshotNativeWindowDetails -Handle ([RiffshotQaNative]::GetForegroundWindow())
    $exePath = $null
    try {
        $exePath = (Get-CimInstance Win32_Process -Filter "ProcessId = $ProcessId" -ErrorAction Stop).ExecutablePath
    }
    catch {}

    return [pscustomobject]@{
        ProcessId = $ProcessId
        Handle = $handle
        HandleHex = $target.HandleHex
        ClientX = $origin.X
        ClientY = $origin.Y
        Width = $target.Width
        Height = $target.Height
        Title = $target.Title
        ClassName = $target.ClassName
        ThreadId = $target.ThreadId
        IsVisible = $target.IsVisible
        IsMinimized = $target.IsMinimized
        ExecutablePath = $exePath
        IsForeground = ($foreground.Handle -eq $handle)
        Foreground = $foreground
    }
}

function Get-RiffshotQaProcessWindowDiagnostics {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [string] $ExpectedExecutablePath,
        [string] $SandboxPath
    )

    Initialize-RiffshotQaNativeMethods
    $process = Get-Process -Id $ProcessId -ErrorAction SilentlyContinue
    $target = Get-RiffshotNativeWindowDetails -Handle ([IntPtr]::Zero)
    $processAlive = $false
    $exitCode = $null
    if ($process) {
        try {
            $process.Refresh()
            $processAlive = -not $process.HasExited
            if ($processAlive) {
                $target = Get-RiffshotNativeWindowDetails -Handle $process.MainWindowHandle
            }
            else {
                $exitCode = $process.ExitCode
            }
        }
        catch {}
    }
    $target.ProcessId = [uint32]$ProcessId
    $foreground = Get-RiffshotNativeWindowDetails -Handle ([RiffshotQaNative]::GetForegroundWindow())
    $observedPath = $null
    try {
        $cim = Get-CimInstance Win32_Process -Filter "ProcessId = $ProcessId" -ErrorAction Stop
        $observedPath = $cim.ExecutablePath
    }
    catch {}
    $logTail = @()
    if ($SandboxPath) {
        $logPath = Join-Path $SandboxPath 'appLog.txt'
        if (Test-Path -LiteralPath $logPath -PathType Leaf) {
            try {
                $logLines = @((Read-RiffshotQaAppLog -LogPath $logPath) -split "\r?\n" | Where-Object { $_ })
                if ($logLines.Length -gt 0) {
                    $start = [math]::Max(0, $logLines.Length - 25)
                    $logTail = @($logLines[$start..($logLines.Length - 1)])
                }
            }
            catch {}
        }
    }

    return [pscustomobject]@{
        ProcessId = $ProcessId
        ProcessAlive = $processAlive
        ExitCode = $exitCode
        ExpectedExecutablePath = $ExpectedExecutablePath
        ObservedExecutablePath = $observedPath
        TargetWindow = $target
        ForegroundWindow = $foreground
        IsTargetForeground = ($target.Handle -ne [IntPtr]::Zero -and $target.Handle -eq $foreground.Handle)
        FocusSummary = New-RiffshotWindowFocusDiagnostic -Target $target -Foreground $foreground
        RecentAppLog = $logTail
    }
}

function Set-RiffshotQaForeground {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [string] $ExpectedExecutablePath,
        [ValidateRange(1, 300)][int] $ReadinessTimeoutSeconds = 20
    )

    Initialize-RiffshotQaNativeMethods
    $process = Get-Process -Id $ProcessId -ErrorAction Stop
    $window = Wait-RiffshotWindowReady -Process $process -TimeoutSeconds $ReadinessTimeoutSeconds `
        -ExpectedExecutablePath $ExpectedExecutablePath
    $target = Get-RiffshotNativeWindowDetails -Handle $window.Handle
    $foregroundHandle = [RiffshotQaNative]::GetForegroundWindow()
    $foreground = Get-RiffshotNativeWindowDetails -Handle $foregroundHandle
    $attempts = [System.Collections.Generic.List[object]]::new()

    if ($foreground.Handle -eq $target.Handle) {
        return [pscustomobject]@{ Window = $window; FocusAttempts = @(); Acquired = $true }
    }

    [void][RiffshotQaNative]::ShowWindow($target.Handle, 9)
    $firstResult = [RiffshotQaNative]::SetForegroundWindow($target.Handle)
    $attempts.Add([pscustomobject]@{ Method = 'SetForegroundWindow(initial)'; Result = $firstResult })
    Start-Sleep -Milliseconds 200
    $foregroundHandle = [RiffshotQaNative]::GetForegroundWindow()
    if ($foregroundHandle -ne $target.Handle) {
        $currentThread = [RiffshotQaNative]::GetCurrentThreadId()
        $foreground = Get-RiffshotNativeWindowDetails -Handle $foregroundHandle
        $threadPairs = [System.Collections.Generic.List[object]]::new()
        foreach ($threadId in @($foreground.ThreadId, $target.ThreadId) | Select-Object -Unique) {
            if ($threadId -and $threadId -ne $currentThread) {
                $attached = [RiffshotQaNative]::AttachThreadInput($currentThread, [uint32]$threadId, $true)
                $errorCode = [Runtime.InteropServices.Marshal]::GetLastWin32Error()
                $attempts.Add([pscustomobject]@{
                    Method = "AttachThreadInput($currentThread,$threadId)"
                    Result = $attached
                    ErrorCode = if ($attached) { 0 } else { $errorCode }
                })
                if ($attached) {
                    $threadPairs.Add([pscustomobject]@{ First = $currentThread; Second = [uint32]$threadId })
                }
            }
        }

        try {
            $attempts.Add([pscustomobject]@{
                Method = 'BringWindowToTop'
                Result = [RiffshotQaNative]::BringWindowToTop($target.Handle)
            })
            $attempts.Add([pscustomobject]@{
                Method = 'SetForegroundWindow(attached)'
                Result = [RiffshotQaNative]::SetForegroundWindow($target.Handle)
            })
            $activePrevious = [RiffshotQaNative]::SetActiveWindow($target.Handle)
            $attempts.Add([pscustomobject]@{
                Method = 'SetActiveWindow'
                Result = ($activePrevious -ne [IntPtr]::Zero)
            })
            $attempts.Add([pscustomobject]@{
                Method = 'SetFocus'
                Result = ([RiffshotQaNative]::SetFocus($target.Handle) -ne [IntPtr]::Zero)
            })
        }
        finally {
            for ($i = $threadPairs.Count - 1; $i -ge 0; $i--) {
                $pair = $threadPairs[$i]
                [void][RiffshotQaNative]::AttachThreadInput($pair.First, $pair.Second, $false)
            }
        }

        $deadline = [DateTime]::UtcNow.AddMilliseconds(1200)
        do {
            Start-Sleep -Milliseconds 100
            $foregroundHandle = [RiffshotQaNative]::GetForegroundWindow()
        } while ($foregroundHandle -ne $target.Handle -and [DateTime]::UtcNow -lt $deadline)
    }

    $foreground = Get-RiffshotNativeWindowDetails -Handle $foregroundHandle
    $isForeground = $foreground.Handle -eq $target.Handle
    if (-not $isForeground) {
        $diagnostic = New-RiffshotWindowFocusDiagnostic -Target $target -Foreground $foreground -Attempts @($attempts)
        throw "Foco recusado; nenhuma entrada foi enviada. $diagnostic. O Windows pode ter negado a troca por foreground-lock/desktop/session; confirme que o processo está na sessão interativa e que a janela não foi substituída."
    }

    try {
        $window = Get-RiffshotWindowInfo -ProcessId $ProcessId
    }
    catch {
        $diagnostics = Get-RiffshotQaProcessWindowDiagnostics -ProcessId $ProcessId
        throw "Captura bloqueada antes de obter a janela: $($_.Exception.Message) $($diagnostics.FocusSummary)"
    }
    return [pscustomobject]@{ Window = $window; FocusAttempts = @($attempts); Acquired = $true }
}

function Send-RiffshotQaKey {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [Parameter(Mandatory = $true)][ValidateSet('ENTER','ESC','UP','DOWN','LEFT','RIGHT','SPACE','W','A','S','D')][string] $Key,
        [ValidateSet('Press','Down','Up')][string] $Action = 'Press'
    )

    try {
        $window = Get-RiffshotWindowInfo -ProcessId $ProcessId
    }
    catch {
        $diagnostics = Get-RiffshotQaProcessWindowDiagnostics -ProcessId $ProcessId
        throw "Entrada de teclado bloqueada antes do envio: $($_.Exception.Message) $($diagnostics.FocusSummary)"
    }
    if (-not $window.IsForeground) {
        $diagnostics = Get-RiffshotQaProcessWindowDiagnostics -ProcessId $ProcessId
        throw "Entrada de teclado bloqueada; nenhuma tecla foi enviada. $($diagnostics.FocusSummary)"
    }
    $keyCodes = @{
        ENTER = 0x0D; ESC = 0x1B; UP = 0x26; DOWN = 0x28; LEFT = 0x25; RIGHT = 0x27
        SPACE = 0x20; W = 0x57; A = 0x41; S = 0x53; D = 0x44
    }
    $code = [byte]$keyCodes[$Key]
    if ($Action -in @('Press','Down')) {
        [RiffshotQaNative]::keybd_event($code, 0, 0, [UIntPtr]::Zero)
    }
    if ($Action -eq 'Press') {
        Start-Sleep -Milliseconds 80
        [RiffshotQaNative]::keybd_event($code, 0, 2, [UIntPtr]::Zero)
    }
    elseif ($Action -eq 'Up') {
        [RiffshotQaNative]::keybd_event($code, 0, 2, [UIntPtr]::Zero)
    }
}

function Invoke-RiffshotQaPlanSteps {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [Parameter(Mandatory = $true)][object[]] $Steps,
        [Parameter(Mandatory = $true)][string] $LogPath,
        [int] $DefaultTimeoutSeconds = 30
    )

    foreach ($step in $Steps) {
        switch ([string]$step.action) {
            'wait' {
                $seconds = [int]$step.seconds
                if ($seconds -lt 0 -or $seconds -gt $DefaultTimeoutSeconds) {
                    throw "Ação wait fora do limite: $seconds s."
                }
                Start-Sleep -Seconds $seconds
            }
            'key' {
                Send-RiffshotQaKey -ProcessId $ProcessId -Key ([string]$step.key) -Action 'Press'
                if ($step.delayMs) { Start-Sleep -Milliseconds ([int]$step.delayMs) }
            }
            'keyHold' {
                $seconds = [int]$step.seconds
                if ($seconds -lt 1 -or $seconds -gt $DefaultTimeoutSeconds) {
                    throw "Ação keyHold fora do limite: $seconds s."
                }
                Send-RiffshotQaKey -ProcessId $ProcessId -Key ([string]$step.key) -Action 'Down'
                try { Start-Sleep -Seconds $seconds }
                finally { Send-RiffshotQaKey -ProcessId $ProcessId -Key ([string]$step.key) -Action 'Up' }
            }
            'waitLog' {
                $pattern = [string]$step.pattern
                if (-not $pattern) { throw 'waitLog requer pattern.' }
                $timeout = if ($step.timeoutSeconds) { [int]$step.timeoutSeconds } else { $DefaultTimeoutSeconds }
                if ($timeout -lt 1 -or $timeout -gt $DefaultTimeoutSeconds) {
                    throw "waitLog fora do limite configurado: $timeout s."
                }
                $text = $null
                $deadline = [DateTime]::UtcNow.AddSeconds($timeout)
                do {
                    if (Test-Path -LiteralPath $LogPath -PathType Leaf) {
                        $text = Read-RiffshotQaAppLog -LogPath $LogPath
                        if ($text -match $pattern) { break }
                    }
                    Start-Sleep -Milliseconds 250
                } while ([DateTime]::UtcNow -lt $deadline)
                if (-not $text -or $text -notmatch $pattern) {
                    throw "Timeout de ${timeout}s aguardando log '$pattern'."
                }
            }
            default {
                throw "Ação de plano desconhecida '$($step.action)'."
            }
        }
    }
}

function Save-RiffshotQaWindowCapture {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][int] $ProcessId,
        [Parameter(Mandatory = $true)][string] $Path
    )

    $window = Get-RiffshotWindowInfo -ProcessId $ProcessId
    if (-not $window.IsForeground) {
        $diagnostics = Get-RiffshotQaProcessWindowDiagnostics -ProcessId $ProcessId
        throw "Captura bloqueada; nenhuma imagem foi gravada. $($diagnostics.FocusSummary)"
    }
    if ($window.Width -lt 320 -or $window.Height -lt 200) {
        throw "Dimensão de janela inválida para captura: $($window.Width)x$($window.Height)."
    }

    Add-Type -AssemblyName System.Drawing
    $bitmap = New-Object System.Drawing.Bitmap($window.Width, $window.Height)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    try {
        $graphics.CopyFromScreen($window.ClientX, $window.ClientY, 0, 0,
            (New-Object System.Drawing.Size($window.Width, $window.Height)))
        $parent = [IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($Path))
        [void][IO.Directory]::CreateDirectory($parent)
        $bitmap.Save($Path, [System.Drawing.Imaging.ImageFormat]::Png)
    }
    finally {
        $graphics.Dispose()
        $bitmap.Dispose()
    }
    return [pscustomobject]@{ Path = [IO.Path]::GetFullPath($Path); Width = $window.Width; Height = $window.Height }
}

function Export-RiffshotQaReport {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory = $true)][AllowEmptyCollection()][System.Collections.Generic.List[object]] $Results,
        [Parameter(Mandatory = $true)][string] $OutputPath,
        [hashtable] $Metadata = @{}
    )

    $report = [ordered]@{
        SchemaVersion = 1
        GeneratedUtc = [DateTime]::UtcNow.ToString('o')
        Metadata = $Metadata
        Summary = [ordered]@{
            Passed = @($Results | Where-Object Status -eq 'PASS').Count
            Failed = @($Results | Where-Object Status -eq 'FAIL').Count
            Blocked = @($Results | Where-Object Status -eq 'BLOCKED').Count
            Skipped = @($Results | Where-Object Status -eq 'SKIPPED').Count
        }
        Results = @($Results)
    }

    $parent = [IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($OutputPath))
    [void][IO.Directory]::CreateDirectory($parent)
    $json = $report | ConvertTo-Json -Depth 8
    [IO.File]::WriteAllText($OutputPath, $json, [Text.UTF8Encoding]::new($false))
    return $report
}

Export-ModuleMember -Function Invoke-RiffshotQaCase, New-RiffshotQaSandbox,
    Get-RiffshotQaRuntimeDependencyManifest, Get-RiffshotQaExternalAssetFiles,
    Test-RiffshotQaRuntimeDependencies, Get-RiffshotQaStartupLogStatus, Read-RiffshotQaAppLog,
    Wait-RiffshotQaInitializationSmoke, Add-RiffshotQaBlockedDependents,
    Wait-RiffshotOwnedProcess, Stop-RiffshotOwnedGame,
    Get-RiffshotPresentMonSummary, Test-RiffshotProfileArtifact,
    Get-RiffshotGpuCounterPaths, Export-RiffshotQaReport,
    Get-RiffshotWindowInfo, Set-RiffshotQaForeground, Send-RiffshotQaKey,
    Get-RiffshotNativeWindowDetails, New-RiffshotWindowFocusDiagnostic,
    Get-RiffshotQaProcessWindowDiagnostics,
    Get-RiffshotWindowsRaceStartupCapability,
    Wait-RiffshotWindowReady,
    Invoke-RiffshotQaPlanSteps, Save-RiffshotQaWindowCapture,
    Set-RiffshotQaResolution, Start-RiffshotQaTelemetryJob,
    Complete-RiffshotQaTelemetryJob
