#pragma once
#include "CoreMinimal.h"
#include "DialogueSlideData.generated.h"

USTRUCT(BlueprintType)
struct FDialogueSlideData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* VoiceLine = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Settings")
	bool bIsTeleportCamera = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Settings")
	bool bIsMovingCamera = false;

	// 📐 Оффсеты позиции и вращения
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Offset", 
		meta = (EditCondition = "bIsTeleportCamera", EditConditionHides))
	FVector CameraStartOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Offset", 
		meta = (EditCondition = "bIsTeleportCamera", EditConditionHides))
	FRotator CameraStartRotOffset = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Offset", 
		meta = (EditCondition = "bIsMovingCamera", EditConditionHides))
	FVector CameraEndOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Offset", 
		meta = (EditCondition = "bIsMovingCamera", EditConditionHides))
	FRotator CameraEndRotOffset = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Movement", 
		meta = (EditCondition = "bIsMovingCamera", EditConditionHides))
	float Speed = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera|Movement")
	float Delay = 0.f;
};