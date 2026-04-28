#pragma once

#include "AnimationStates.generated.h"

//CPP에서 생성한 Enum은 블루프린트 환경에서 자산으로 잡히지 않는다. (변수로는 사용이 됨) 
//그래서 블루프린트로 존재하는 ETestSharing를 똑같이 만듦.
UENUM(BlueprintType)
enum class ETestSharingState : uint8
{
	Idle    UMETA(DisplayName = "Idle"),
	Walk    UMETA(DisplayName = "Walk"),
	Run     UMETA(DisplayName = "Run"),
	Attack  UMETA(DisplayName = "Attack"),
	Death   UMETA(DisplayName = "Death")
};
