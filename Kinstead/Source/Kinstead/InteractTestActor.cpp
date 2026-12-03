#include "InteractTestActor.h"
#include "NetDebugComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AInteractTestActor::AInteractTestActor()
{
	bReplicates = true;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	// 기본 큐브를 C++에서 바로 지정 → 배치만 하면 보임
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(
		TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		Mesh->SetStaticMesh(Cube.Object);
	}

	NetDebug = CreateDefaultSubobject<UNetDebugComponent>(TEXT("NetDebug"));
	
}

void AInteractTestActor::ServerPoke_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("[Server] Poke 도착"));
	
}

void AInteractTestActor::OnInteract(APawn* By)
{
	UE_LOG(LogTemp, Warning, TEXT("[Server] %s 가 상호작용"), *GetNameSafe(By));
}