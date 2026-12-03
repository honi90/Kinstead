#include "NetDebugComponent.h"
#include "DrawDebugHelpers.h"

UNetDebugComponent::UNetDebugComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

static const TCHAR* RoleToString(ENetRole Role)
{
	switch (Role)
	{
	case ROLE_Authority:       return TEXT("Authority");
	case ROLE_AutonomousProxy: return TEXT("Autonomous");
	case ROLE_SimulatedProxy:  return TEXT("Simulated");
	default:                   return TEXT("None");
	}
}

void UNetDebugComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* MyActor = GetOwner();
	if (!MyActor)
	{
		return;
	}

	const AActor* NetOwner = MyActor->GetOwner();
	const FString Text = FString::Printf(TEXT("Local: %s / Remote: %s\nOwner: %s"),
		RoleToString(MyActor->GetLocalRole()),
		RoleToString(MyActor->GetRemoteRole()),
		NetOwner ? *NetOwner->GetName() : TEXT("null"));

	const bool bServer = MyActor->GetNetMode() == NM_DedicatedServer;

	const FVector Loc(0.f, 0.f, bServer ? 160.f : 110.f);
	const FColor  Color = bServer ? FColor::Red : FColor::Green;

	DrawDebugString(GetWorld(), Loc, Text, MyActor, Color, DeltaTime);
	// TestBaseActor 기준 상대 위치, Duration 0 = 한 프레임
	// DrawDebugString(GetWorld(), FVector(0.f, 0.f, 120.f), Text, MyActor,
	// 	FColor::Yellow, 0.f, true);
}
