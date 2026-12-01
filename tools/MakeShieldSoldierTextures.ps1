Add-Type -AssemblyName System.Drawing
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class ShieldRecolor
{
	public static void Run(string src, string dst, int r, int g, int b, float darkLimit, float satLimit, float refLum)
	{
		using (Bitmap input = new Bitmap(src))
		using (Bitmap bmp = new Bitmap(input.Width, input.Height, PixelFormat.Format32bppArgb))
		{
			using (Graphics gr = Graphics.FromImage(bmp)) { gr.DrawImage(input, 0, 0, input.Width, input.Height); }
			Rectangle rect = new Rectangle(0, 0, bmp.Width, bmp.Height);
			BitmapData data = bmp.LockBits(rect, ImageLockMode.ReadWrite, PixelFormat.Format32bppArgb);
			int bytes = data.Stride * bmp.Height;
			byte[] px = new byte[bytes];
			Marshal.Copy(data.Scan0, px, 0, bytes);
			for (int i = 0; i < bytes; i += 4)
			{
				float pb = px[i] / 255f, pg = px[i + 1] / 255f, pr = px[i + 2] / 255f;
				float max = Math.Max(pr, Math.Max(pg, pb));
				float min = Math.Min(pr, Math.Min(pg, pb));
				float sat = max > 0.0001f ? (max - min) / max : 0f;
				float lum = 0.299f * pr + 0.587f * pg + 0.114f * pb;
				float wDark = Clamp01((darkLimit - lum) / (darkLimit * 0.35f));
				float wSat = Clamp01((satLimit - sat) / (satLimit * 0.4f));
				float w = wDark * wSat;
				if (w <= 0f) continue;
				float k = (float)Math.Pow(lum / refLum, 0.85);
				float nr = Clamp01(r / 255f * k), ng = Clamp01(g / 255f * k), nb = Clamp01(b / 255f * k);
				px[i + 2] = (byte)(255f * (pr + (nr - pr) * w));
				px[i + 1] = (byte)(255f * (pg + (ng - pg) * w));
				px[i] = (byte)(255f * (pb + (nb - pb) * w));
			}
			Marshal.Copy(px, 0, data.Scan0, bytes);
			bmp.UnlockBits(data);
			bmp.Save(dst, ImageFormat.Png);
		}
	}
	static float Clamp01(float v) { return v < 0f ? 0f : (v > 1f ? 1f : v); }
}
"@

$swatDir = Join-Path $PSScriptRoot "..\MaxData\textures\swat"
$pistolDir = Join-Path $env:USERPROFILE "Downloads\OpenGameArt\Pistol\Textures\Pistol_2"
$swatDir = (Resolve-Path $swatDir).Path

[ShieldRecolor]::Run((Join-Path $swatDir "Swat_Body_Color.PNG"), (Join-Path $swatDir "SwatS_Body_Color.png"), 112, 96, 70, 0.30, 0.25, 0.14)
[ShieldRecolor]::Run((Join-Path $swatDir "Swat_HeadGear_Color.PNG"), (Join-Path $swatDir "SwatS_HeadGear_Color.png"), 112, 96, 70, 0.26, 0.22, 0.14)
Copy-Item (Join-Path $pistolDir "Pistol_2_Albedo.png") (Join-Path $swatDir "SwatS_Pistol_Color.png") -Force
Copy-Item (Join-Path $pistolDir "Pistol_2_Normal.png") (Join-Path $swatDir "SwatS_Pistol_Normal.png") -Force
