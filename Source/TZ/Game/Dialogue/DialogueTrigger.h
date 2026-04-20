#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DialogueSlideData.h"
#include "DialogueTrigger.generated.h"

class UBoxComponent;
class UDialogueWidget;

UCLASS()
class TZ_API ADialogueTrigger : public AActor
{
	GENERATED_BODY()

public:
	ADialogueTrigger();
	void AdvanceSlide(int32 NextIndex);
	void ReturnCameraAndControl();
	bool TryStartDialogue();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components") UBoxComponent* TriggerBox;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dialogue") TArray<FDialogueSlideData> Slides;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI") TSubclassOf<UDialogueWidget> DialogueWidgetClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings") bool bIsVoluntary = true;

	// 🛠️ Отрисовка гизмов только в редакторе
	UPROPERTY(EditAnywhere, Category = "Debug") bool bDrawCameraGizmos = true;

	UFUNCTION() void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	bool ValidateData() const;
	
	UDialogueWidget* ActiveWidget = nullptr;
	bool bIsDialogueActive = false;
	bool bWaitingForInput = false;
	int32 CurrentSlideIndex = 0;
	
	FVector CamStartWorld, CamEndWorld;
	FVector PreviousCameraEndWorld = FVector::ZeroVector;
	
	FRotator CurrentSlideRotStart = FRotator::ZeroRotator;
	FRotator CurrentSlideRotEnd = FRotator::ZeroRotator;
	FRotator PreviousCameraEndRot = FRotator::ZeroRotator;

	float CamMoveProgress = 0.f;
	float CamMoveDuration = 0.f;
	bool bIsMovingCamera = false;
	float CurrentDelayTimer = 0.f;
	bool bIsDelaying = false;

	void StartDialogue();
	void SetupCameraForSlide(int32 Index);
	
	TWeakObjectPtr<APlayerController> CachedPC;
	TWeakObjectPtr<APlayerCameraManager> CachedCamMgr;
	bool bShouldTick = false;
};