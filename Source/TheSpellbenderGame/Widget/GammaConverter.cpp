#include "GammaConverter.h"
#include "Misc/DefaultValueHelper.h"
#include "Internationalization/Text.h"

void AGammaConverter::InverseGammaCorrection()
{
	float R = FMath::Pow(InputColor.R / 255.f, 2.2f) * 255.f;
	float G = FMath::Pow(InputColor.G / 255.f, 2.2f) * 255.f;
	float B = FMath::Pow(InputColor.B / 255.f, 2.2f) * 255.f;
	OutputColor = FColor(R, G, B, InputColor.A);
	
	Modify();
}

