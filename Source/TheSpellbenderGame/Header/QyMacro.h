#pragma once

#define PRINT(Color, Text) if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Color, TEXT(Text));
#define PRINTF(Duration, Text, ...)\
if (GEngine) GEngine->AddOnScreenDebugMessage(-1, Duration, FColor::Red, FString::Printf(TEXT(Text), ##__VA_ARGS__));

THESPELLBENDERGAME_API DECLARE_LOG_CATEGORY_EXTERN(QyLog, Log, All);
THESPELLBENDERGAME_API DECLARE_LOG_CATEGORY_EXTERN(LogQyExperience, Log, All);


// WIP
// #define QYLOG(CategoryName, Verbosity, Format, ...) UE_LOGFMT(CategoryName, Verbosity, "{Class}, {Line}: Format", StaticClass()->GetName(), __LINE__, __VA_ARGS__)
	
// Copy paste
// UE_LOGFMT(QyLog, Error, "{Class}, {Line}: Something is nullptr.", GetClass()->GetName(), __LINE__);