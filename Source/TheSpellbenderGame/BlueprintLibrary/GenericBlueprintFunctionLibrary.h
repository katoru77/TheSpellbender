// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/SkillInputComponent.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GenericBlueprintFunctionLibrary.generated.h"

#define GETCHARACTERDATA() UGenericBlueprintFunctionLibrary::GetCharacterData(this)

class UCharacterData;
class UCapsuleComponent;

USTRUCT(BlueprintType)
struct F3DRectangle
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FVector Vertex1 = FVector(0, 0, 0);
	UPROPERTY(BlueprintReadWrite)
	FVector Vertex2 = FVector(0, 0, 0);
	UPROPERTY(BlueprintReadWrite)
	FVector Vertex3 = FVector(0, 0, 0);
	UPROPERTY(BlueprintReadWrite)
	FVector Vertex4 = FVector(0, 0, 0);
};

UCLASS()
class THESPELLBENDERGAME_API UGenericBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable, Category="QyLibrary|Debug", meta=(WorldContext="WorldContextObject", DevelopmentOnly))
	static void DrawDebugRectangleFrustum(const UObject* WorldContextObject, const F3DRectangle& Rectangle1, const F3DRectangle& Rectangle2, float Duration=0.f, float Thickness = 0.f);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Debug")
	static TArray<FVector> GetCapsuleSixPoints(UCapsuleComponent* Capsule);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Math")
	static FVector GetCapsuleTopPoint(UCapsuleComponent* Capsule);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Math")
    static FVector GetCapsuleBottomPoint(UCapsuleComponent* Capsule);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Math")
	static FVector GetRandomPerpendicularUnitVector(FVector Vector);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Math")
    static float CalculateAngleFromSides(float a, float b, float c);

	// Leave default properties for them to be automatically copied from the InSlateBrush
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="QyLibrary|Slate")
	static FSlateBrush ModifySlateBrush(const FSlateBrush& InSlateBrush,
		FSlateColor TintColor = FSlateColor(),
		TEnumAsByte<enum ESlateBrushDrawType::Type> DrawAs = ESlateBrushDrawType::NoDrawType,
		TEnumAsByte<enum ESlateBrushTileType::Type> Tiling = ESlateBrushTileType::NoTile,
		TEnumAsByte<enum ESlateBrushMirrorType::Type> Mirroring = ESlateBrushMirrorType::NoMirror,
		FDeprecateSlateVector2D ImageSize = FDeprecateSlateVector2D(),
		FMargin Margin = FMargin()
	);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta = (WorldContext = "WorldContextObject"), Category="QyLibrary")
	static UCharacterData* GetCharacterData(const UObject* WorldContextObject);

	// ChatGPT, half verified, tested code
	// LineDirection length doesn't matter, the length is auto set to 200% of SphereRadius
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static bool GetFirstLineSphereIntersectionPoint(
		const FVector& LineStart,
		const FVector& LineDirection,
		const FVector& SphereCenter,
		float SphereRadius,
		FVector& OutIntersectionPoint
	);

	// ChatGPT, read, unverified code
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static FVector GetClosestPointOnSphere(const FVector& Point, const FVector& SphereCenter, float SphereRadius);
	
	// ChatGPT, read, unverified code
	UFUNCTION(BlueprintCallable, BlueprintPure)
	static float AngleBetweenVectors(const FVector& A, const FVector& B);

	UFUNCTION()
	static FGameplayTag GetHighestRarityTag(const TArray<FGameplayTag>& RarityTags);


};