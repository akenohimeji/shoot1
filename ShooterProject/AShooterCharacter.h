#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AShooterCharacter.generated.h"

UCLASS()
class SHOOTERPROJECT_API AAShooterCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAShooterCharacter();

protected:
    virtual void BeginPlay() override;

    // Переменные для настройки управления в Блупринте (Enhanced Input)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* FireAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* ReloadAction;

    // Функции обработки ввода
    void StartFire();
    void StopFire();
    void ManualReload();

    // Коллбэк-функция, которая сработает, когда в оружии кончатся патроны
    UFUNCTION()
    void OnWeaponClipEmpty();

    // Ссылка на текущее спаунившееся оружие
    UPROPERTY()
    class AWeaponBase* CurrentWeapon;

    // Вспомогательная функция для спауна оружия
    void SpawnDefaultWeapon();

public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
