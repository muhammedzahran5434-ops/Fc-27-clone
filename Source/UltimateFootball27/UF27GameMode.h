#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UF27GameMode.generated.h"

UCLASS()
class ULTIMATEFOOTBALL27_API AUF27GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AUF27GameMode();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UF27|Match")
    float MatchLengthSeconds = 300.0f;

private:
    void BuildPitch();
    void BuildStadium();
    void AddCube(const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void AddGoal(float XPosition);
    void SpawnTeams();
    void SpawnReferee();
    void UpdateMatchClock(float DeltaSeconds);
    void CheckGoal();
    void ResetAfterGoal();
    void UpdateScoreboard();

    class AUF27Ball* MatchBall = nullptr;
    float ElapsedSeconds = 0.0f;
    float HudUpdateAccumulator = 0.0f;
    int32 HomeScore = 0;
    int32 AwayScore = 0;
    bool bMatchFinished = false;
};
