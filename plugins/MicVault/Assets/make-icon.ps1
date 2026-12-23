# Renders the MicVault app icon (Amber Signal: #FFC300 on #101014) as a
# 256x256 PNG, then wraps the PNG into a valid Vista+ .ico container
# (ICONDIR + single ICONDIRENTRY + embedded PNG). Windows scales it down.
$ErrorActionPreference = 'Stop'

Add-Type -AssemblyName System.Drawing

$size = 256
$bmp = New-Object System.Drawing.Bitmap($size, $size)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([System.Drawing.Color]::Transparent)

$obsidian = [System.Drawing.Color]::FromArgb(255, 16, 16, 20)
$surface  = [System.Drawing.Color]::FromArgb(255, 26, 26, 31)
$amber    = [System.Drawing.Color]::FromArgb(255, 255, 195, 0)
$amberDim = [System.Drawing.Color]::FromArgb(255, 138, 106, 0)
$inset    = [System.Drawing.Color]::FromArgb(255, 10, 10, 13)

function RoundRect([System.Drawing.Graphics]$gr, [System.Drawing.Brush]$b, [float]$x, [float]$y, [float]$w, [float]$h, [float]$r) {
    $p = New-Object System.Drawing.Drawing2D.GraphicsPath
    $d = $r * 2
    $p.AddArc($x, $y, $d, $d, 180, 90)
    $p.AddArc($x + $w - $d, $y, $d, $d, 270, 90)
    $p.AddArc($x + $w - $d, $y + $h - $d, $d, $d, 0, 90)
    $p.AddArc($x, $y + $h - $d, $d, $d, 90, 90)
    $p.CloseFigure()
    $gr.FillPath($b, $p)
    $p.Dispose()
}

# --- rounded obsidian plate (full-bleed, 16% corner radius) ---
$plateBrush = New-Object System.Drawing.SolidBrush($obsidian)
RoundRect $g $plateBrush 0 0 256 256 40
$plateBrush.Dispose()

# --- subtle inner surface panel ---
$surfBrush = New-Object System.Drawing.SolidBrush($surface)
RoundRect $g $surfBrush 20 20 216 216 24
$surfBrush.Dispose()

# --- amber mic glyph (centered) ---
$pen = New-Object System.Drawing.Pen($amber, 9)
$pen.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
$pen.EndCap   = [System.Drawing.Drawing2D.LineCap]::Round

# capsule head: rounded rect 116x74 centered at (128, 96)
$capBrush = New-Object System.Drawing.SolidBrush($amber)
RoundRect $g $capBrush 70 58 116 76 30

# grille lines: obsidian verticals inside capsule
$grillePen = New-Object System.Drawing.Pen($inset, 4)
for ($i = 1; $i -le 4; $i++) {
    $x = 70 + $i * (116 / 5)
    $g.DrawLine($grillePen, $x, 68, $x, 124)
}
$grillePen.Dispose()

# capsule outline (slightly darker amber ring)
$ringPen = New-Object System.Drawing.Pen($amberDim, 3)
$g.DrawArc($ringPen, 70, 58, 116, 76, 0, 360)
$ringPen.Dispose()

# neck: vertical line from capsule bottom to body
$g.DrawLine($pen, 128, 134, 128, 168)

# body: trapezoid stand bracket
$pts = @(
    (New-Object System.Drawing.PointF(100, 168)),
    (New-Object System.Drawing.PointF(156, 168)),
    (New-Object System.Drawing.PointF(146, 196)),
    (New-Object System.Drawing.PointF(110, 196))
)
$bodyBrush = New-Object System.Drawing.SolidBrush($amber)
$g.FillPolygon($bodyBrush, $pts)

# base: horizontal bar
RoundRect $g $bodyBrush 84 202 88 12 6
$bodyBrush.Dispose()

# floor line
$floorPen = New-Object System.Drawing.Pen($amberDim, 4)
$floorPen.StartCap = [System.Drawing.Drawing2D.LineCap]::Round
$floorPen.EndCap   = [System.Drawing.Drawing2D.LineCap]::Round
$g.DrawLine($floorPen, 88, 224, 168, 224)
$floorPen.Dispose()

$pen.Dispose()
$g.Dispose()

# --- save PNG ---
$pngPath = Join-Path $PSScriptRoot 'icon-256.png'
$bmp.Save($pngPath, [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()

# --- wrap PNG into .ico ---
$pngBytes = [System.IO.File]::ReadAllBytes($pngPath)
$ms = New-Object System.IO.MemoryStream
$bw = New-Object System.IO.BinaryWriter($ms)
# ICONDIR: reserved=0, type=1, count=1
$bw.Write([UInt16]0); $bw.Write([UInt16]1); $bw.Write([UInt16]1)
# ICONDIRENTRY: 256 -> width/height bytes 0, colors 0, reserved 0, planes 1, bitcount 32,
# size = png length, offset = 6 + 16 = 22
$bw.Write([Byte]0); $bw.Write([Byte]0); $bw.Write([Byte]0); $bw.Write([Byte]0)
$bw.Write([UInt16]1); $bw.Write([UInt16]32)
$bw.Write([UInt32]$pngBytes.Length); $bw.Write([UInt32]22)
$bw.Write($pngBytes)
$bw.Flush()
[System.IO.File]::WriteAllBytes((Join-Path $PSScriptRoot 'icon.ico'), $ms.ToArray())
$bw.Dispose(); $ms.Dispose()

Write-Output "icon.ico + icon-256.png written to $PSScriptRoot"
