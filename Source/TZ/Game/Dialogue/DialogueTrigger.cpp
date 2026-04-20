#include "DialogueTrigger.h"
#include "DialogueWidget.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"

ADialogueTrigger::ADialogueTrigger()
{
	PrimaryActorTick.bCanEverTick = true;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADialogueTrigger::OnOverlapBegin);
	SetRootComponent(TriggerBox);
	
	TriggerBox->SetGenerateOverlapEvents(true);
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ADialogueTrigger::BeginPlay()
{
	Super::BeginPlay();
	if (!ValidateData())
	{
		Destroy();
		return;
	}
	CachedPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	CachedCamMgr = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
    
	SetActorTickEnabled(false);
}

bool ADialogueTrigger::ValidateData() const
{
	if (!DialogueWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: DialogueWidgetClass не задан!"), *GetActorLabel());
		return false;
	}
	if (Slides.Num() == 0 || Slides[0].Text.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("%s: Первый слайд пуст или отсутствует!"), *GetActorLabel());
		return false;
	}
	return true;
}

bool ADialogueTrigger::TryStartDialogue()
{
	if (!bWaitingForInput || bIsDialogueActive) return false;
    
	bWaitingForInput = false; // Сразу сбрасываем, чтобы E не спамило
	StartDialogue();          // Теперь вызываем приватную логику
	return true;
}

void ADialogueTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsDialogueActive) return;
	
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (OtherActor != PlayerPawn) return;

	if (!bIsVoluntary)
	{
		StartDialogue();
	}
	else
	{
		bWaitingForInput = true;
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Нажмите [E] для диалога"));
	}
}

void ADialogueTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsDialogueActive || !ActiveWidget) return;
	if (bWaitingForInput)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PC && PC->IsInputKeyDown(EKeys::E)) { bWaitingForInput = false; StartDialogue(); }
		return;
	}
	if (bIsDelaying)
	{
		CurrentDelayTimer -= DeltaTime;
		if (CurrentDelayTimer <= 0.f) { bIsDelaying = false; ActiveWidget->PlayCurrentSlide(); }
		return;
	}
	if (bIsMovingCamera)
	{
		CamMoveProgress += DeltaTime / CamMoveDuration;
		if (CamMoveProgress >= 1.f)
		{
			CamMoveProgress = 1.f; bIsMovingCamera = false;
			const FDialogueSlideData& Slide = Slides[CurrentSlideIndex];
			if (Slide.Delay > 0.f) { CurrentDelayTimer = Slide.Delay; bIsDelaying = true; }
			else { ActiveWidget->PlayCurrentSlide(); }
		}
		float T = FMath::Clamp(CamMoveProgress, 0.f, 1.f);
		FVector NewLoc = FMath::Lerp(CamStartWorld, CamEndWorld, T);
		FQuat StartQ = CurrentSlideRotStart.Quaternion();
		FQuat EndQ   = CurrentSlideRotEnd.Quaternion();
		FRotator NewRot = FQuat::Slerp(StartQ, EndQ, T).Rotator();

		
		auto CamMgr = CachedCamMgr.Get();
		
		if (CamMgr) CamMgr->SetActorLocationAndRotation(NewLoc, NewRot, false, nullptr, ETeleportType::TeleportPhysics);
	}
}

void ADialogueTrigger::SetupCameraForSlide(int32 Index)
{
	if (Index >= Slides.Num()) return;
	const FDialogueSlideData& Slide = Slides[Index];
	FVector ActorLoc = GetActorLocation();
	FRotator ActorRot = GetActorRotation();
	APlayerCameraManager* CamMgr = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	if (!CamMgr) return;

	FVector CamStart = Slide.bIsTeleportCamera ? (ActorLoc + Slide.CameraStartOffset) : PreviousCameraEndWorld;
	FVector CamEnd   = Slide.bIsMovingCamera  ? (ActorLoc + Slide.CameraEndOffset)   : CamStart;

	FRotator CamStartRot = Slide.bIsTeleportCamera ? (ActorRot + Slide.CameraStartRotOffset) : PreviousCameraEndRot;
	FRotator CamEndRot   = Slide.bIsMovingCamera    ? (ActorRot + Slide.CameraEndRotOffset)   : CamStartRot;

	if (Slide.bIsTeleportCamera)
	{
		CamMgr->SetActorLocationAndRotation(CamStart, CamStartRot, false, nullptr, ETeleportType::TeleportPhysics);
	}

	if (Slide.bIsMovingCamera)
	{
		CamStartWorld = CamStart;
		CamEndWorld   = CamEnd;
		CurrentSlideRotStart = CamStartRot;
		CurrentSlideRotEnd   = CamEndRot;
		
		float Distance = FVector::Distance(CamStartWorld, CamEndWorld);
		CamMoveDuration = FMath::Max(Distance / FMath::Max(Slide.Speed, 1.f), 0.05f);
		CamMoveProgress = 0.f;
		bIsMovingCamera = true;
		CurrentDelayTimer = Slide.Delay;
	}
	else
	{
		bIsMovingCamera = false;
		if (Slide.Delay > 0.f)
		{
			CurrentDelayTimer = Slide.Delay;
			bIsDelaying = true;
		}
		else ActiveWidget->PlayCurrentSlide();
	}

	PreviousCameraEndWorld = CamEnd;
	PreviousCameraEndRot   = CamEndRot;
}

void ADialogueTrigger::StartDialogue()
{
	bIsDialogueActive = true;
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	APlayerCameraManager* CamMgr = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	if (!PC || !CamMgr) return;

	PC->bAutoManageActiveCameraTarget = false;
	PC->SetIgnoreMoveInput(true);
	PC->FlushPressedKeys();

	if (APawn* Pawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		if (UCharacterMovementComponent* MoveComp = Pawn->FindComponentByClass<UCharacterMovementComponent>())
			MoveComp->Velocity = FVector::ZeroVector;
	}

	PC->SetViewTargetWithBlend(CamMgr, 0.1f, EViewTargetBlendFunction::VTBlend_Linear);

	FInputModeUIOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->SetShowMouseCursor(true);

	ActiveWidget = CreateWidget<UDialogueWidget>(PC, DialogueWidgetClass);
	if (ActiveWidget)
	{
		ActiveWidget->SetupDialogue(Slides, this);
		ActiveWidget->AddToViewport(9998);
		
		CurrentSlideIndex = 0;
		PreviousCameraEndWorld = CamMgr->GetCameraLocation();
		
		SetupCameraForSlide(0);
	}
	bIsDialogueActive = true;
	SetActorTickEnabled(true);
}

void ADialogueTrigger::AdvanceSlide(int32 NextIndex)
{
	if (NextIndex >= Slides.Num())
	{
		ReturnCameraAndControl();
		return;
	}
	CurrentSlideIndex = NextIndex;
	SetupCameraForSlide(NextIndex);
}

void ADialogueTrigger::ReturnCameraAndControl()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC) return;

	// 1. Возвращаем камеру и управление движением
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	PC->SetViewTargetWithBlend(PlayerPawn, 1.0f, EViewTargetBlendFunction::VTBlend_Linear);
	
	PC->SetIgnoreMoveInput(false); // Включаем ввод обратно

	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->SetShowMouseCursor(false);
	
	// Сбрасываем флаги состояния
	bIsDialogueActive = false;
	bIsDelaying = false;
	bIsMovingCamera = false;
	if (ActiveWidget) ActiveWidget->RemoveFromParent();
	ActiveWidget = nullptr;
	
	bIsDialogueActive = false;
	SetActorTickEnabled(false);
}