// Copyright Epic Games, Inc. All Rights Reserved.

#include "KinsteadCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InteractTestActor.h"
#include "Kinstead.h"
#include "MiningNode.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

AKinsteadCharacter::AKinsteadCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AKinsteadCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	Params.Condition = ELifetimeCondition::COND_OwnerOnly;

	DOREPLIFETIME_WITH_PARAMS_FAST(AKinsteadCharacter, OreCount, Params);
}


void AKinsteadCharacter::ServerMine_Implementation()
{
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, AMiningNode::StaticClass(), Found);
	for (AActor* A : Found)
	{
		if (FVector::Dist(A->GetActorLocation(), GetActorLocation()) < 300.f)
		{
			if (AMiningNode* Node = Cast<AMiningNode>(A))
			{
				const bool bOk = Node->TryMine();
				if (bOk)
				{
					++OreCount;
					MARK_PROPERTY_DIRTY_FROM_NAME(AKinsteadCharacter, OreCount, this);
				}
				ClientMineResult(bOk);
				return;
			}
		}
	}

	ClientMineResult(false);
}

void AKinsteadCharacter::ClientMineResult_Implementation(bool bSuccess)
{
	UKismetSystemLibrary::PrintString(this,
		bSuccess ? TEXT("광석을 캤다!") : TEXT("캘 수 있는 광석이 없다"),
		true, true,
		bSuccess ? FLinearColor::Green : FLinearColor::Red, 2.f);
}


void AKinsteadCharacter::OnRep_OreCount()
{
	UKismetSystemLibrary::PrintString(this,
	FString::Printf(TEXT("내 광석: %d"), OreCount),
	true, true, FLinearColor(0.3f, 0.8f, 1.f), 2.f);
}


void AKinsteadCharacter::ServerInteract_Implementation()
{
	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, AInteractTestActor::StaticClass(), Found);
	for (AActor* A : Found)
	{
		if (FVector::Dist(A->GetActorLocation(), GetActorLocation()) < 300.f)
		{
			Cast<AInteractTestActor>(A)->OnInteract(this);
		}
	}
}

void AKinsteadCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AKinsteadCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AKinsteadCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AKinsteadCharacter::Look);
	}
	else
	{
		UE_LOG(LogKinstead, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AKinsteadCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AKinsteadCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AKinsteadCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AKinsteadCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AKinsteadCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AKinsteadCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}
