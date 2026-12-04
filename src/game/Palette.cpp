#include "Common.h"
#include "Palette.h"

Palette *Palette::common = NULL;

void Palette::SetCommon(Palette *pal)
{
	common = pal;
}

Palette *Palette::GetCommon(void)
{
	return common;
}

int Palette::Find(const Color &color)
{
	int bestIndex = 0;
	int bestDSq = 255*255*3;
	for (int i = 0; i < SIZEOF(colors); ++i)
	{
		Color &c = colors[i];
		int dr = (int)color.r - (int)c.r;
		int dg = (int)color.g - (int)c.g;
		int db = (int)color.b - (int)c.b;
		int dSq = dr*dr + dg*dg + db*db;
		if (dSq < bestDSq)
		{
			bestIndex = i;
			bestDSq = dSq;
		}
	}
	return bestIndex;
}
