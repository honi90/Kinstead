#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NetDebugComponent.generated.h"

// 액터 머리 위에 LocalRole / RemoteRole / Owner를 표시하는 디버그 컴포넌트
// 데디 서버는 렌더링이 없으므로 클라이언트 창에서만 보인다
UCLASS(ClassGroup=(Debug), meta=(BlueprintSpawnableComponent))
class KINSTEAD_API UNetDebugComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNetDebugComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
};
