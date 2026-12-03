#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MiningNode.generated.h"

class UStaticMeshComponent;
class UNetDebugComponent;

UCLASS()
class KINSTEAD_API AMiningNode : public AActor
{
	GENERATED_BODY()
public:
	AMiningNode();
	
	bool TryMine();

	UFUNCTION(NetMulticast, Unreliable)
	void MulticastPlayMineEffect();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNetDebugComponent> NetDebug;

private:
	UPROPERTY(ReplicatedUsing = OnRep_RemainingOre)
	int32 RemainingOre = 3;

	UFUNCTION()
	void OnRep_RemainingOre();

	void UpdateVisual();
	void SetRemainingOre(int32 NewValue);
};