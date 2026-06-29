#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AWeaponBase.generated.h" // ЭТОТ ИНКЛУД ДОЛЖЕН БЫТЬ ПОСЛЕДНИМ ПЕРЕД DECLARE_DYNAMIC...


// Декларация динамического многоадресного делегата (нужен для автоперезарядки)
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnClipEmptySignature);

UCLASS()
class SHOOTERPROJECT_API AWeaponBase : public AActor
{
    GENERATED_BODY()

public:
    AWeaponBase();

    // Функции стрельбы (вызываются из персонажа)
    void StartFire();
    void StopFire();

    // Функции перезарядки
    void ChangeClip();       // Должна быть публичной
    bool IsClipFull() const; // Проверка на полную обойму
    bool CanReload() const;  // Расширенные условия перезарядки
    void Reload();           // Новая общая функция перезарядки

    // Делегат, который будет оповещать, что патроны кончились
    UPROPERTY(BlueprintAssignable, Category = "Weapon")
    FOnClipEmptySignature OnClipEmpty;

protected:
    virtual void BeginPlay() override;

    void Fire(); // Логика одного выстрела по таймеру
    void DecrementBullets(); // Уменьшение патронов

    UPROPERTY(EditDefaultsOnly, Category = "Weapon")
    float FireRate = 0.1f; // Скорость стрельбы (время между выстрелами)

    UPROPERTY(EditDefaultsOnly, Category = "Weapon")
    int32 MaxCurrentAmmo = 30; // Вместимость магазина

    UPROPERTY(EditDefaultsOnly, Category = "Weapon")
    int32 MaxTotalAmmo = 120; // Максимум патронов в запасе

    int32 CurrentAmmo; // Текущие патроны в магазине
    int32 TotalAmmo;   // Текущие патроны в запасе

    FTimerHandle FireTimerHandle; // Хэндл таймера для автоматической стрельбы
};
