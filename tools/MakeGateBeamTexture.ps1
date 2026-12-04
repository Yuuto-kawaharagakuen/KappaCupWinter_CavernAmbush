Add-Type -AssemblyName System.Drawing
$root = Split-Path -Parent $PSScriptRoot
$src = Join-Path $root "MaxData\textures\props\BossGate_Photo.jpg"
$dst = Join-Path $root "MaxData\textures\props\GateBeam.png"
$photo = [System.Drawing.Bitmap]::FromFile($src)
$crop = New-Object System.Drawing.Rectangle 1782, 620, 122, 950
$out = New-Object System.Drawing.Bitmap 256, 2048
$g = [System.Drawing.Graphics]::FromImage($out)
$g.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$g.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
$g.DrawImage($photo, (New-Object System.Drawing.Rectangle 0, 0, 256, 2048), $crop, [System.Drawing.GraphicsUnit]::Pixel)
$g.Dispose()
$photo.Dispose()
$out.RotateFlip([System.Drawing.RotateFlipType]::Rotate90FlipNone)
$out.Save($dst, [System.Drawing.Imaging.ImageFormat]::Png)
$out.Dispose()
$dst
