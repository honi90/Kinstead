#include "MiningNode.h"
#include "NetDebugComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

AMiningNode::AMiningNode()
{
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube( TEXT("/Engine/BasicShapes/Cube.Cube"));

	if (Cube.Succeeded())
	{
		Mesh->SetStaticMesh(Cube.Object);
		
	}

	NetDebug = CreateDefaultSubobject<UNetDebugComponent>(TEXT("NetDebug"));   // ← 빠졌던 줄
}

bool AMiningNode::TryMine()
{
	if (!HasAuthority() || RemainingOre <= 0)
	{
		return false;
	}

	SetRemainingOre(RemainingOre - 1);
	MulticastPlayMineEffect();
	return true;
}

void AMiningNode::GetLifetimeReplicatedProps(
	TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	// 조건 없음 → 관련된 모든 클라에 복제
	DOREPLIFETIME_WITH_PARAMS_FAST(AMiningNode, RemainingOre, Params);
}


void AMiningNode::OnRep_RemainingOre()
{
	UpdateVisual();
	UKismetSystemLibrary::PrintString(this,
		FString::Printf(TEXT("노드 잔량: %d"), RemainingOre),
		true, true, FLinearColor::Yellow, 2.f);
}

void AMiningNode::UpdateVisual()
{
	const float Scale = 0.4f + 0.2f * RemainingOre;
	Mesh->SetWorldScale3D(FVector(Scale));
}
void AMiningNode::SetRemainingOre(int32 NewValue)
{
	RemainingOre = NewValue;
	// MARK_PROPERTY_DIRTY_FROM_NAME(AMiningNode, RemainingOre, this);
	UpdateVisual();
}

void AMiningNode::MulticastPlayMineEffect_Implementation()
{
	// [서버 + 관련된 모든 클라에서 실행]
	UKismetSystemLibrary::PrintString(this, TEXT("곡괭이 소리!"),
		true, true, FLinearColor(1.f, 0.5f, 0.f), 2.f);
}