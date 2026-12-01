$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$texDir = Join-Path $root 'MaxData\textures\props'
$phDir = Join-Path $env:USERPROFILE 'Downloads\PolyHaven'
$acgDir = Join-Path $env:USERPROFILE 'Downloads\ambientCG'
New-Item -ItemType Directory -Force $texDir | Out-Null

$polyHavenAssets = [ordered]@{
    'stone_fire_pit' = 'hp_firepit'; 'brass_pot_01' = 'hp_brasspot'; 'pot_enamel_01' = 'hp_enamelpot'; 'ceramic_pot' = 'hp_ceramicpot'
    'wooden_bucket_01' = 'hp_bucket'; 'wooden_stool_02' = 'hp_stool'; 'small_wooden_table_01' = 'hp_table'; 'wooden_bookshelf_worn' = 'hp_shelf'
    'bolt_action_rifle_7_62' = 'hp_rifle'; 'wooden_handle_saber' = 'hp_saber'; 'wicker_basket_01' = 'hp_basket'; 'dry_branches_medium_01' = 'hp_branches'
}
foreach ($asset in $polyHavenAssets.Keys) {
    $short = $polyHavenAssets[$asset]
    Copy-Item (Join-Path $phDir "$asset\$($asset)_diff_1k.jpg") (Join-Path $texDir "$($short)_diff_1k.jpg") -Force
    Copy-Item (Join-Path $phDir "$asset\$($asset)_nor_dx_1k.jpg") (Join-Path $texDir "$($short)_nor_dx_1k.jpg") -Force
}

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

public static class HideoutTextures
{
    const int SIZE = 1024;

    static byte[] Load(string path, int size, int tile)
    {
        using (Bitmap src = new Bitmap(path))
        using (Bitmap bmp = new Bitmap(size, size, PixelFormat.Format24bppRgb))
        {
            using (Graphics g = Graphics.FromImage(bmp))
            {
                g.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
                int cell = size / tile;
                for (int y = 0; y < tile; y++)
                {
                    for (int x = 0; x < tile; x++)
                    {
                        g.DrawImage(src, x * cell, y * cell, cell, cell);
                    }
                }
            }
            return GetPixels(bmp);
        }
    }

    static byte[] GetPixels(Bitmap bmp)
    {
        BitmapData data = bmp.LockBits(new Rectangle(0, 0, bmp.Width, bmp.Height), ImageLockMode.ReadOnly, PixelFormat.Format24bppRgb);
        byte[] pixels = new byte[data.Stride * bmp.Height];
        Marshal.Copy(data.Scan0, pixels, 0, pixels.Length);
        bmp.UnlockBits(data);
        return pixels;
    }

    static void Save(byte[] pixels, string path)
    {
        using (Bitmap bmp = new Bitmap(SIZE, SIZE, PixelFormat.Format24bppRgb))
        {
            BitmapData data = bmp.LockBits(new Rectangle(0, 0, SIZE, SIZE), ImageLockMode.WriteOnly, PixelFormat.Format24bppRgb);
            Marshal.Copy(pixels, 0, data.Scan0, pixels.Length);
            bmp.UnlockBits(data);
            bmp.Save(path, ImageFormat.Png);
        }
    }

    static double Hash(int x, int y)
    {
        int h = x * 374761393 + y * 668265263;
        h = (h ^ (h >> 13)) * 1274126177;
        return ((h ^ (h >> 16)) & 0xffff) / 65535.0;
    }

    static double SmoothNoise(double x, double y)
    {
        int ix = (int)Math.Floor(x);
        int iy = (int)Math.Floor(y);
        double fx = x - ix;
        double fy = y - iy;
        fx = fx * fx * (3.0 - 2.0 * fx);
        fy = fy * fy * (3.0 - 2.0 * fy);
        double a = Hash(ix, iy);
        double b = Hash(ix + 1, iy);
        double c = Hash(ix, iy + 1);
        double d = Hash(ix + 1, iy + 1);
        return (a + (b - a) * fx) + ((c + (d - c) * fx) - (a + (b - a) * fx)) * fy;
    }

    static double Fbm(double x, double y)
    {
        return SmoothNoise(x, y) * 0.55 + SmoothNoise(x * 2.1 + 17.0, y * 2.1 + 5.0) * 0.3 + SmoothNoise(x * 4.3 + 3.0, y * 4.3 + 11.0) * 0.15;
    }

    static int[] RugColor(int px, int py)
    {
        int x = (int)(px + (SmoothNoise(py / 90.0, 3.0) - 0.5) * 14.0);
        int y = (int)(py + (SmoothNoise(px / 90.0, 9.0) - 0.5) * 10.0);
        int[] red = { 150, 38, 30 };
        int[] ochre = { 196, 134, 52 };
        int[] indigo = { 38, 44, 82 };
        int[] cream = { 214, 194, 152 };
        int[] dark = { 52, 28, 22 };
        double u = (double)x / SIZE;
        double v = (double)y / SIZE;
        double edge = Math.Min(Math.Min(u, 1.0 - u), Math.Min(v, 1.0 - v));
        if (edge < 0.035) return dark;
        if (edge < 0.06) return cream;
        if (edge < 0.11)
        {
            double t = (u < 0.11 || u > 0.89) ? v : u;
            double tooth = Math.Abs(((t * 40.0) % 1.0) - 0.5) * 2.0;
            double inner = (edge - 0.06) / 0.05;
            return inner < tooth ? indigo : ochre;
        }
        if (edge < 0.13) return cream;
        double cu = (u - 0.5) * 3.0;
        double cv = (v - 0.5) * 2.0;
        double cellU = cu - Math.Floor(cu + 0.5);
        double cellV = cv - Math.Floor(cv + 0.5);
        double d = Math.Abs(cellU) * 1.6 + Math.Abs(cellV);
        if (d < 0.18) return cream;
        if (d < 0.30) return indigo;
        if (d < 0.38) return ochre;
        if (d < 0.43) return dark;
        double stripe = Math.Abs(((v * 18.0) % 1.0) - 0.5);
        return stripe < 0.06 ? dark : red;
    }

    public static void MakeRug(string weaveColor, string weaveNormal, string outColor, string outNormal)
    {
        byte[] weave = Load(weaveColor, SIZE, 6);
        byte[] result = new byte[weave.Length];
        int stride = SIZE * 3;
        for (int y = 0; y < SIZE; y++)
        {
            for (int x = 0; x < SIZE; x++)
            {
                int i = y * stride + x * 3;
                double lum = (weave[i] + weave[i + 1] + weave[i + 2]) / (3.0 * 255.0);
                double row = 0.92 + 0.08 * Math.Sin(y * Math.PI / 3.0);
                double detail = (0.75 + 0.5 * lum) * row;
                double wear = 0.8 + 0.25 * Fbm(x / 140.0, y / 140.0);
                int[] c = RugColor(x, y);
                double u = (double)x / SIZE;
                double v = (double)y / SIZE;
                double edge = Math.Min(Math.Min(u, 1.0 - u), Math.Min(v, 1.0 - v));
                double sand = 0.1 + 0.25 * Fbm(x / 90.0 + 7.0, y / 90.0 + 3.0) + Math.Max(0.0, 0.12 - edge) * 2.0;
                sand = Math.Min(sand, 0.55);
                for (int k = 0; k < 3; k++)
                {
                    int ch = 2 - k;
                    double value = c[ch] * detail * wear;
                    double sandColor = ch == 0 ? 179 : (ch == 1 ? 151 : 114);
                    value = value * (1.0 - sand) + sandColor * sand;
                    result[i + k] = (byte)Math.Max(0, Math.Min(255, value));
                }
            }
        }
        Save(result, outColor);
        Save(Load(weaveNormal, SIZE, 6), outNormal);
    }

    public static void MakeTinted(string color, string normal, int tile, double r, double g, double b, string outColor, string outNormal)
    {
        byte[] src = Load(color, SIZE, tile);
        double[] mul = { b, g, r };
        for (int i = 0; i < src.Length; i += 3)
        {
            for (int k = 0; k < 3; k++)
            {
                src[i + k] = (byte)Math.Max(0, Math.Min(255, src[i + k] * mul[k]));
            }
        }
        Save(src, outColor);
        Save(Load(normal, SIZE, tile), outNormal);
    }
}
'@

[HideoutTextures]::MakeRug(
    (Join-Path $acgDir 'Fabric036\Fabric036_1K-JPG_Color.jpg'),
    (Join-Path $acgDir 'Fabric036\Fabric036_1K-JPG_NormalDX.jpg'),
    (Join-Path $texDir 'Prop_Rug_diff.png'),
    (Join-Path $texDir 'Prop_Rug_nor.png'))
[HideoutTextures]::MakeTinted(
    (Join-Path $acgDir 'Fabric085\Fabric085_1K-JPG_Color.jpg'),
    (Join-Path $acgDir 'Fabric085\Fabric085_1K-JPG_NormalDX.jpg'),
    2, 0.85, 0.78, 0.72,
    (Join-Path $texDir 'Prop_Blanket_diff.png'),
    (Join-Path $texDir 'Prop_Blanket_nor.png'))
[HideoutTextures]::MakeTinted(
    (Join-Path $acgDir 'Fabric061\Fabric061_1K-JPG_Color.jpg'),
    (Join-Path $acgDir 'Fabric061\Fabric061_1K-JPG_NormalDX.jpg'),
    2, 1.0, 0.86, 0.66,
    (Join-Path $texDir 'Prop_Cloth_diff.png'),
    (Join-Path $texDir 'Prop_Cloth_nor.png'))
[HideoutTextures]::MakeTinted(
    (Join-Path $acgDir 'Carpet016\Carpet016_1K-JPG_Color.jpg'),
    (Join-Path $acgDir 'Carpet016\Carpet016_1K-JPG_NormalDX.jpg'),
    2, 0.82, 0.72, 0.6,
    (Join-Path $texDir 'Prop_Bedroll_diff.png'),
    (Join-Path $texDir 'Prop_Bedroll_nor.png'))
'hideout textures done'
