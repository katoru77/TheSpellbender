// Fill out your copyright notice in the Description page of Project Settings.


#include "GenericBlueprintFunctionLibrary.h"

#include "Components/CapsuleComponent.h"
#include "GameMode/QyGameInstance.h"
#include "GameMode/QyGameMode.h"
#include "Header/QyGameplayTag.h"
#include "Kismet/KismetMathLibrary.h"

class AQyGameMode;

void UGenericBlueprintFunctionLibrary::DrawDebugRectangleFrustum(const UObject* WorldContextObject, const F3DRectangle& Rectangle1, const F3DRectangle& Rectangle2, float Duration, float Thickness)
{
#if ENABLE_DRAW_DEBUG
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (World == nullptr)
	{
		return;
	}
	
	DrawDebugLine(World, Rectangle1.Vertex1, Rectangle1.Vertex2, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex2, Rectangle1.Vertex3, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex3, Rectangle1.Vertex4, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex4, Rectangle1.Vertex1, FColor::Red, false, Duration, 0, Thickness);
	
	DrawDebugLine(World, Rectangle2.Vertex1, Rectangle2.Vertex2, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle2.Vertex2, Rectangle2.Vertex3, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle2.Vertex3, Rectangle2.Vertex4, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle2.Vertex4, Rectangle2.Vertex1, FColor::Red, false, Duration, 0, Thickness);

	DrawDebugLine(World, Rectangle1.Vertex1, Rectangle2.Vertex1, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex2, Rectangle2.Vertex2, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex3, Rectangle2.Vertex3, FColor::Red, false, Duration, 0, Thickness);
	DrawDebugLine(World, Rectangle1.Vertex4, Rectangle2.Vertex4, FColor::Red, false, Duration, 0, Thickness);
#endif
}

TArray<FVector> UGenericBlueprintFunctionLibrary::GetCapsuleSixPoints(UCapsuleComponent* Capsule)
{
	FVector CapsuleLocation = Capsule->GetComponentLocation();
	float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	float Radius = Capsule->GetScaledCapsuleRadius();

	TArray<FVector> Points;
	Points.Add(CapsuleLocation + FVector(Radius, 0, 0));       // Front
	Points.Add(CapsuleLocation + FVector(- Radius, 0, 0));     // Back
	Points.Add(CapsuleLocation + FVector(0, Radius, 0));       // Right
	Points.Add(CapsuleLocation + FVector(0, - Radius, 0));     // Left
	Points.Add(CapsuleLocation + FVector(0, 0, HalfHeight));   // Top
	Points.Add(CapsuleLocation + FVector(0, 0, - HalfHeight)); // Bottom
	
	return Points;
}

FVector UGenericBlueprintFunctionLibrary::GetCapsuleTopPoint(UCapsuleComponent* Capsule)
{
	FVector CapsuleLocation = Capsule->GetComponentLocation();
	float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();

	return CapsuleLocation + FVector(0, 0, HalfHeight);
}

FVector UGenericBlueprintFunctionLibrary::GetCapsuleBottomPoint(UCapsuleComponent* Capsule)
{
	FVector CapsuleLocation = Capsule->GetComponentLocation();
	float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();

	return CapsuleLocation + FVector(0, 0, - HalfHeight);
}

FVector UGenericBlueprintFunctionLibrary::GetRandomPerpendicularUnitVector(FVector Vector)
{
	FVector VectorA = UKismetMathLibrary::Normal(Vector);

	float Ax = VectorA.X;
	float Ay = VectorA.Y;
	float Az = VectorA.Z;
	if (Az == 0.f) { Az = 0.001; }
	
	float Bx = FMath::FRandRange(0.f, 1.f);
	float By = FMath::FRandRange(0.f, 1.f);
	float Bz = - (Ax * Bx + Ay * By) / Az;

	FVector VectorB = UKismetMathLibrary::Normal(FVector(Bx, By, Bz));
	return VectorB;
}

float UGenericBlueprintFunctionLibrary::CalculateAngleFromSides(float a, float b, float c)
{
	if (b == 0.f || c == 0.f)
	{
		return 0.f;
	}
	return FMath::Acos( (b*b + c*c - a*a) / (2*b*c) );
}

FSlateBrush UGenericBlueprintFunctionLibrary::ModifySlateBrush(const FSlateBrush& InSlateBrush, FSlateColor TintColor, TEnumAsByte<ESlateBrushDrawType::Type> DrawAs, TEnumAsByte<ESlateBrushTileType::Type> Tiling, TEnumAsByte<ESlateBrushMirrorType::Type> Mirroring, FDeprecateSlateVector2D ImageSize, FMargin Margin)
{
	FSlateBrush OutSlateBrush = InSlateBrush;
	if (TintColor != FSlateColor()) { OutSlateBrush.TintColor = TintColor; }
	if (DrawAs != ESlateBrushDrawType::NoDrawType) { OutSlateBrush.DrawAs = DrawAs; }
	if (Tiling != ESlateBrushTileType::NoTile) { OutSlateBrush.Tiling = Tiling; }
	if (Mirroring != ESlateBrushMirrorType::NoMirror) { OutSlateBrush.Mirroring = Mirroring; }
	if (ImageSize != FDeprecateSlateVector2D()) { OutSlateBrush.ImageSize = ImageSize; }
	if (Margin != FMargin()) { OutSlateBrush.Margin = Margin; }
	return OutSlateBrush;
}

UCharacterData* UGenericBlueprintFunctionLibrary::GetCharacterData(const UObject* WorldContextObject)
{
	if (AQyGameMode* QyGameMode = WorldContextObject->GetWorld()->GetAuthGameMode<AQyGameMode>())
	{
		return QyGameMode->CharacterData;
	}
	return nullptr;
}

bool UGenericBlueprintFunctionLibrary::GetFirstLineSphereIntersectionPoint(const FVector& LineStart, const FVector& LineDirection, const FVector& SphereCenter, float SphereRadius, FVector& OutIntersectionPoint)
{
	// Direction vector of the line (normalized)
	FVector LineDirectionNormalized = LineDirection.GetSafeNormal();
	float LineLength = SphereRadius * 2;

	// Vector from sphere center to line start
	FVector StartToCenter = LineStart - SphereCenter;

	// Coefficients for quadratic equation At^2 + Bt + C = 0
	float A = FVector::DotProduct(LineDirectionNormalized, LineDirectionNormalized);
	float B = 2.0f * FVector::DotProduct(StartToCenter, LineDirectionNormalized);
	float C = FVector::DotProduct(StartToCenter, StartToCenter) - (SphereRadius * SphereRadius);

	// Discriminant
	float Discriminant = (B * B) - (4.0f * A * C);

	// No intersection if discriminant is negative
	if (Discriminant < 0.0f)
	{
		return false;
	}

	// Calculate the two potential intersection points (t1 and t2)
	float SqrtDiscriminant = FMath::Sqrt(Discriminant);
	float TwoA = 2.0f * A;

	float IntersectionTime1 = (-B - SqrtDiscriminant) / TwoA;
	float IntersectionTime2 = (-B + SqrtDiscriminant) / TwoA;

	// Check if intersection points lie within the segment [0, LineLength]
	float ClosestIntersectionTime = -1.0f;

	if (IntersectionTime1 >= 0.0f && IntersectionTime1 <= LineLength)
	{
		ClosestIntersectionTime = IntersectionTime1;
	}
	else if (IntersectionTime2 >= 0.0f && IntersectionTime2 <= LineLength)
	{
		ClosestIntersectionTime = IntersectionTime2;
	}

	if (ClosestIntersectionTime >= 0.0f)
	{
		OutIntersectionPoint = LineStart + (LineDirectionNormalized * ClosestIntersectionTime);
		return true;
	}

	return false;
}

FVector UGenericBlueprintFunctionLibrary::GetClosestPointOnSphere(const FVector& Point, const FVector& SphereCenter, float SphereRadius)
{
	// Direction from sphere center to the point
	FVector Direction = Point - SphereCenter;

	// Handle the case when the point is at the center of the sphere
	if (Direction.IsNearlyZero())
	{
		// Arbitrarily choose a point on the sphere (e.g., along X axis)
		return SphereCenter + FVector(SphereRadius, 0.0f, 0.0f);
	}

	// Normalize the direction to get the direction vector
	Direction.Normalize();

	// Closest point is along this direction at a distance of SphereRadius from center
	return SphereCenter + Direction * SphereRadius;
}

float UGenericBlueprintFunctionLibrary::AngleBetweenVectors(const FVector& A, const FVector& B)
{
	FVector VectorA = A;
	FVector VectorB = B;

	// Normalize the vectors
	VectorA.Normalize();
	VectorB.Normalize();

	// Dot product
	float DotProduct = FVector::DotProduct(VectorA, VectorB);

	// Clamp to avoid NaN from acos due to float inaccuracies
	DotProduct = FMath::Clamp(DotProduct, -1.0f, 1.0f);

	// Get angle in radians
	float AngleRadians = FMath::Acos(DotProduct);

	// Convert to degrees
	return FMath::RadiansToDegrees(AngleRadians);
}

FGameplayTag UGenericBlueprintFunctionLibrary::GetHighestRarityTag(const TArray<FGameplayTag>& RarityTags)
{
	FGameplayTag HighestRarityTag = FGameplayTag::EmptyTag;
	if (RarityTags.Contains(QyTag::TAG_Item_Rarity_Common)) { HighestRarityTag = QyTag::TAG_Item_Rarity_Common; }
	if (RarityTags.Contains(QyTag::TAG_Item_Rarity_Rare)) { HighestRarityTag = QyTag::TAG_Item_Rarity_Rare; }
	if (RarityTags.Contains(QyTag::TAG_Item_Rarity_Epic)) { HighestRarityTag = QyTag::TAG_Item_Rarity_Epic; }
	if (RarityTags.Contains(QyTag::TAG_Item_Rarity_Legendary)) { HighestRarityTag = QyTag::TAG_Item_Rarity_Legendary; }
	if (RarityTags.Contains(QyTag::TAG_Item_Rarity_Mythic)) { HighestRarityTag = QyTag::TAG_Item_Rarity_Mythic; }
	
	return HighestRarityTag;
}





