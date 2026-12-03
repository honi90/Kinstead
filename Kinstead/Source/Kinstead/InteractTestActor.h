#pragma once

#include "CoreMinimal.h"
#include "NetDebugComponent.h"
#include "GameFramework/Actor.h"
#include "InteractTestActor.generated.h"
UCLASS()
class KINSTEAD_API AInteractTestActor : public AActor
{
	GENERATED_BODY()
public:
	AInteractTestActor();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNetDebugComponent> NetDebug;

	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerPoke();

	void OnInteract(APawn* By);
	
};
