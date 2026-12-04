$root = Split-Path -Parent $PSScriptRoot
$dl = Join-Path $env:USERPROFILE "Downloads\Sketchfab"
$texDir = Join-Path $root "MaxData\textures\captain"
$outDir = Join-Path $root "Game\Assets\modelData"
$texconv = "C:\my\02_Git\01_k2Engine\GameTemplate\tools\3dsMaxScripts\texconv.exe"
New-Item -ItemType Directory -Force $texDir | Out-Null

$charSrc = Join-Path $dl "character-type-tactical-man-1\textures"
$rpgSrc = Join-Path $dl "rpg-7-free-model\textures"
$maps = @(
	@($charSrc, "Character_(Type_Tactical_Man_1)_Body_diffu.png", "Cap_Body_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Body_norma.png", "Cap_Body_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Hat_diffus.png", "Cap_Hat_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Hat_normal.png", "Cap_Hat_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Bottom_dif.png", "Cap_Pants_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Bottom_nor.png", "Cap_Pants_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Shoes_diff.png", "Cap_Shoes_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Shoes_norm.png", "Cap_Shoes_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Top_diffus.png", "Cap_Top_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Top_normal.png", "Cap_Top_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Eyewear_di.png", "Cap_Eyewear_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Eyewear_no.png", "Cap_Eyewear_N.png", $false),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Glove_diff.png", "Cap_Glove_C.png", $true),
	@($charSrc, "Character_(Type_Tactical_Man_1)_Glove_norm.png", "Cap_Glove_N.png", $false),
	@($rpgSrc, "export_1_black_metal_BaseColor.png", "Rpg_Metal_C.png", $true),
	@($rpgSrc, "export_1_black_metal_Normal.png", "Rpg_Metal_N.png", $false),
	@($rpgSrc, "export_1_plastek_BaseColor.png", "Rpg_Grip_C.png", $true),
	@($rpgSrc, "export_1_plastek_Normal.png", "Rpg_Grip_N.png", $false),
	@($rpgSrc, "export_1_wood_BaseColor.png", "Rpg_Wood_C.png", $true),
	@($rpgSrc, "export_1_wood_Normal.png", "Rpg_Wood_N.png", $false),
	@($rpgSrc, "export_1_with_metal_BaseColor.png", "Rpg_Trigger_C.png", $true),
	@($rpgSrc, "export_1_with_metal_Normal.png", "Rpg_Trigger_N.png", $false),
	@($rpgSrc, "export_1_bast_BaseColor.png", "Rpg_Bast_C.png", $true),
	@($rpgSrc, "export_1_bast_Normal.png", "Rpg_Bast_N.png", $false),
	@($rpgSrc, "export_1_rocket_BaseColor.png", "Rpg_Rocket_C.png", $true),
	@($rpgSrc, "export_1_rocket_Normal.png", "Rpg_Rocket_N.png", $false)
)

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class CaptainRecolor
{
	static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
	public static void Run(string src, string dst, float[] dark, float[] mid, float[] light, float strength)
	{
		Bitmap bmp;
		using (var tmp = new Bitmap(src)) { bmp = new Bitmap(tmp.Width, tmp.Height, PixelFormat.Format32bppArgb); using (var g = Graphics.FromImage(bmp)) g.DrawImage(tmp, 0, 0, tmp.Width, tmp.Height); }
		var rect = new Rectangle(0, 0, bmp.Width, bmp.Height);
		var data = bmp.LockBits(rect, ImageLockMode.ReadWrite, PixelFormat.Format32bppArgb);
		int n = data.Stride * data.Height;
		var px = new byte[n];
		Marshal.Copy(data.Scan0, px, 0, n);
		for (int i = 0; i < n; i += 4)
		{
			float b = px[i] / 255f, gr = px[i + 1] / 255f, r = px[i + 2] / 255f;
			float l = 0.299f * r + 0.587f * gr + 0.114f * b;
			float[] c = new float[3];
			for (int k = 0; k < 3; k++)
				c[k] = l < 0.45f ? Lerp(dark[k], mid[k], l / 0.45f) : Lerp(mid[k], light[k], Math.Min((l - 0.45f) / 0.4f, 1f));
			float[] o = { r, gr, b };
			for (int k = 0; k < 3; k++)
			{
				float v = Lerp(o[k], c[k] / 255f, strength);
				px[i + 2 - k] = (byte)Math.Max(0, Math.Min(255, (int)(v * 255f + 0.5f)));
			}
		}
		Marshal.Copy(px, 0, data.Scan0, n);
		bmp.UnlockBits(data);
		bmp.Save(dst, ImageFormat.Png);
		bmp.Dispose();
	}
}
"@

$recolor = @("Cap_Top_C.png", "Cap_Pants_C.png")
$dark = [float[]](22, 6, 6)
$mid = [float[]](86, 20, 18)
$light = [float[]](150, 64, 50)

foreach ($m in $maps) {
	$dst = Join-Path $texDir $m[2]
	if ($recolor -contains $m[2]) {
		[CaptainRecolor]::Run((Join-Path $m[0] $m[1]), $dst, $dark, $mid, $light, 0.85)
	}
	else {
		Copy-Item (Join-Path $m[0] $m[1]) $dst -Force
	}
	if ($m[3]) {
		& $texconv -vflip -f BC7_UNORM -srgb -w 1024 -h 1024 -y -o $outDir $dst | Out-Null
	}
	else {
		& $texconv -vflip -f BC7_UNORM -w 1024 -h 1024 -y -o $outDir $dst | Out-Null
	}
}
