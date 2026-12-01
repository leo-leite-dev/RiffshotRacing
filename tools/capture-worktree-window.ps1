param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,

    [Parameter(Mandatory = $true)]
    [string] $Worktree,

    [Parameter(Mandatory = $true)]
    [string] $OutputPath,

    [Int64] $WindowHandle = 0
)

$ErrorActionPreference = 'Stop'

$root = (Resolve-Path -LiteralPath $Worktree).Path
$expectedExe = [IO.Path]::GetFullPath((Join-Path $root 'bin\Release\RRR3d.exe'))
$process = Get-Process -Id $ProcessId -ErrorAction Stop
$processInfo = Get-CimInstance Win32_Process |
    Where-Object { $_.ProcessId -eq $ProcessId } | Select-Object -First 1
if (-not $processInfo.ExecutablePath -or
    -not [string]::Equals([IO.Path]::GetFullPath($processInfo.ExecutablePath),
        $expectedExe, [StringComparison]::OrdinalIgnoreCase)) {
    throw "PID $ProcessId não pertence ao executável da worktree informada: $expectedExe"
}

if (-not ('RrrWindowCapture' -as [type])) {
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;

public static class RrrWindowCapture
{
    [StructLayout(LayoutKind.Sequential)]
    public struct RECT { public int Left, Top, Right, Bottom; }

    [DllImport("user32.dll", SetLastError = true)]
    public static extern bool EnumWindows(EnumWindowsProc callback, IntPtr extra);
    public delegate bool EnumWindowsProc(IntPtr hwnd, IntPtr extra);

    [DllImport("user32.dll", SetLastError = true)]
    public static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint processId);
    [DllImport("user32.dll", SetLastError = true)]
    public static extern bool GetWindowRect(IntPtr hwnd, out RECT rect);
    [DllImport("user32.dll", SetLastError = true)]
    public static extern bool IsWindowVisible(IntPtr hwnd);
    [DllImport("user32.dll", SetLastError = true)]
    public static extern bool PrintWindow(IntPtr hwnd, IntPtr hdc, uint flags);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    public static extern int GetWindowText(IntPtr hwnd, System.Text.StringBuilder text, int count);
}
'@
}

$found = @()
$callback = [RrrWindowCapture+EnumWindowsProc] {
    param([IntPtr] $hwnd, [IntPtr] $extra)
    [uint32] $ownerPid = 0
    [void][RrrWindowCapture]::GetWindowThreadProcessId($hwnd, [ref] $ownerPid)
    if ($ownerPid -eq $ProcessId -and [RrrWindowCapture]::IsWindowVisible($hwnd)) {
        $rect = New-Object RrrWindowCapture+RECT
        if ([RrrWindowCapture]::GetWindowRect($hwnd, [ref] $rect) -and
            $rect.Right -gt $rect.Left -and $rect.Bottom -gt $rect.Top) {
            $script:found += [pscustomobject]@{ Handle = $hwnd; Rect = $rect }
        }
    }
    return $true
}
[void][RrrWindowCapture]::EnumWindows($callback, [IntPtr]::Zero)

if ($WindowHandle -ne 0) {
    $target = $found | Where-Object { $_.Handle.ToInt64() -eq $WindowHandle } | Select-Object -First 1
} else {
    $target = $found | Sort-Object { ($_.Rect.Right - $_.Rect.Left) * ($_.Rect.Bottom - $_.Rect.Top) } -Descending | Select-Object -First 1
}
if (-not $target) {
    throw "Nenhuma janela visível correspondente ao PID $ProcessId e HWND $WindowHandle foi encontrada."
}

$rect = $target.Rect
$width = $rect.Right - $rect.Left
$height = $rect.Bottom - $rect.Top
Add-Type -AssemblyName System.Drawing
$bitmap = New-Object -TypeName System.Drawing.Bitmap -ArgumentList $width, $height
$graphics = [System.Drawing.Graphics]::FromImage($bitmap)
$dc = $graphics.GetHdc()
try {
    # PW_RENDERFULLCONTENT asks DWM to render the target window without bringing it to foreground.
    if (-not [RrrWindowCapture]::PrintWindow($target.Handle, $dc, 2)) {
        throw "PrintWindow falhou para PID $ProcessId / HWND 0x$('{0:X}' -f $target.Handle.ToInt64())."
    }
} finally {
    $graphics.ReleaseHdc($dc)
    $graphics.Dispose()
}

$resolvedOutput = [IO.Path]::GetFullPath($OutputPath)
$parent = [IO.Path]::GetDirectoryName($resolvedOutput)
if (-not [IO.Directory]::Exists($parent)) { [void][IO.Directory]::CreateDirectory($parent) }
$bitmap.Save($resolvedOutput, [System.Drawing.Imaging.ImageFormat]::Png)
$bitmap.Dispose()
$titleBuilder = New-Object System.Text.StringBuilder 512
[void][RrrWindowCapture]::GetWindowText($target.Handle, $titleBuilder, $titleBuilder.Capacity)

[pscustomobject]@{
    Worktree = $root
    ProcessId = $ProcessId
    WindowHandle = '0x{0:X}' -f $target.Handle.ToInt64()
    WindowTitle = $titleBuilder.ToString()
    OutputPath = $resolvedOutput
    Width = $width
    Height = $height
    CaptureMethod = 'PrintWindow(PW_RENDERFULLCONTENT)'
}
