param(
    [Parameter(Mandatory = $true)]
    [string] $Worktree
)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path -LiteralPath $Worktree).Path
$runtime = Join-Path $root 'bin\Release'
$exe = Join-Path $runtime 'RRR3d.exe'

if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) {
    throw "RRR3d.exe não existe no runtime desta worktree: $exe"
}

# This game writes settings, progress and appLog.txt relative to its executable.
# Never launch another process against a runtime directory already in use.
$active = Get-CimInstance Win32_Process -Filter "Name = 'RRR3d.exe'" |
    Where-Object { $_.ExecutablePath -and
        [string]::Equals([IO.Path]::GetFullPath($_.ExecutablePath),
            [IO.Path]::GetFullPath($exe), [StringComparison]::OrdinalIgnoreCase) }

if ($active) {
    $ids = ($active | ForEach-Object { $_.ProcessId }) -join ', '
    throw "Este runtime já está em uso por RRR3d.exe PID(s) $ids. Use a cópia de outra worktree; nenhum processo foi interrompido."
}

$process = Start-Process -FilePath $exe -WorkingDirectory $runtime -PassThru
$deadline = [DateTime]::UtcNow.AddSeconds(15)
$windowHandle = [Int64] 0
$windowTitle = ''
do {
    Start-Sleep -Milliseconds 250
    $process.Refresh()
    $windowHandle = $process.MainWindowHandle.ToInt64()
    $windowTitle = $process.MainWindowTitle
} while ($windowHandle -eq 0 -and [DateTime]::UtcNow -lt $deadline -and -not $process.HasExited)

[pscustomobject]@{
    Worktree = $root
    Runtime = $runtime
    ProcessId = $process.Id
    WindowHandle = if ($windowHandle) { '0x{0:X}' -f $windowHandle } else { $null }
    WindowTitle = $windowTitle
    Log = Join-Path $runtime 'appLog.txt'
}
