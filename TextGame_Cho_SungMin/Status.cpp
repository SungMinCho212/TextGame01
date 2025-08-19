#include <algorithm>
#include "Status.h"
#include <string>
#include <iostream>

int Status::Clamp(int v, int low, int hi)
{
    if (v < low) return low;
    if (v > hi) return hi;
    return v;
}
int Status::Get(StatIndex i) const
{
    return status[i];
}
int Status::Max(int v)
{
    if (v < 0) return 0;
    return v;
}

Status::Status()
    : status{ 50, 50, 50, 50, 10, 5 }, p_Hppotion(5), p_Mppotion(5)
{
}

Status::Status(int hp, int maxHp, int mp, int mxMp, int ap, int dp, int hpPotion, int mpPosion)
{
    status[MaxHp] = (maxHp > 0) ? maxHp : 50;
    status[MaxMp] = (mxMp > 0) ? mxMp : 50;

    status[Hp] = Clamp(hp, 0, status[MaxHp]);
    status[Mp] = Clamp(mp, 0, status[MaxMp]);

    status[Ap] = ap;
    status[Dp] = dp;

    p_Hppotion = (hpPotion >= 0) ? hpPotion : 0;
    p_Mppotion = (mpPosion >= 0) ? mpPosion : 0;
}

void Status::SetMaxHp(int v)
{
    if (v <= 50)
    {
        std::cout << "최대 HP는 최소 50보다 커야 합니다.\n";
    }
    else
    {
        status[MaxHp] = v;
        // 현재 HP가 새 Max를 넘지 않도록 정리
        status[Hp] = Clamp(status[Hp], 0, status[MaxHp]);
    }
}

void Status::SetHp(int v)
{
    status[Hp] = Clamp(v, 0, status[MaxHp]);
}

void Status::SetMaxMp(int v)
{
    if (v <= 50)
    {
        std::cout << "최대 MP는 최소 50보다 커야 합니다.\n";
    }
    else
    {
        status[MaxMp] = v;
        status[Mp] = Clamp(status[Mp], 0, status[MaxMp]);
    }
}

void Status::SetMp(int v)
{
    status[Mp] = Clamp(v, 0, status[MaxMp]);
}

void Status::SetAp(int v)
{
    status[Ap] = v;
}

void Status::SetDp(int v)
{
    status[Dp] = v;
}

void Status::SetPotion(int count, int* p_HppotionPtr, int* p_MppotionPtr)
{
    // call by pointer: 외부에서 건네준 주소에 count를 기록
    if (p_HppotionPtr) *p_HppotionPtr = count;
    if (p_MppotionPtr) *p_MppotionPtr = count;

    // 동시에 내부 상태도 일치시켜 둠(편의)
    p_Hppotion = count;
    p_Mppotion = count;
}

void Status::UseHppotion()
{
    if (p_Hppotion <= 0)
    {
        std::cout << "HP 포션이 없습니다.\n";
        return;
    }

    --p_Hppotion;

    int current = GetHp();
    int max = GetMaxHp();
    int amount = 20; // 회복량

    int newValue = current + amount;
    if (newValue > max) {
        int recovered = max - current;
        SetHp(max);
        std::cout << "HP +" << recovered << " (최대치 도달: " << max << "), 남은 HP포션: " << p_Hppotion << "\n";
    }
    else {
        SetHp(newValue);
        std::cout << "HP +" << amount << " (현재 " << GetHp() << "), 남은 HP포션: " << p_Hppotion << "\n";
    }
}


void Status::UseMppotion()
{
    if (p_Mppotion <= 0)
    {
        std::cout << "MP 포션이 없습니다.\n";
        return;
    }

    --p_Mppotion;

    int current = GetMp();
    int max = GetMaxMp();
    int amount = 20; // 회복량

    int newValue = current + amount;
    if (newValue > max) {
        int recovered = max - current; // 실제 회복된 양
        SetMp(max);
        std::cout << "MP +" << recovered << " (최대치 도달: " << max << "), 남은 MP포션: " << p_Mppotion << "\n";
    }
    else {
        SetMp(newValue);
        std::cout << "MP +" << amount << " (현재 " << GetMp() << "), 남은 MP포션: " << p_Mppotion << "\n";
    }
}

void Status::HpLevelup()
{
    int oldMax = GetMaxHp();
    int newMax = oldMax << 1 ;          // 최대치 두 배 (비트 연산자)
    int increase = newMax - oldMax;   // 늘어난 양

    SetMaxHp(newMax);
    SetHp(GetHp() + increase);        // 현재값도 그만큼 늘림

    std::cout << "HP 레벨업! (현재 " << GetHp()
        << " / Max " << GetMaxHp() << ")\n";
}

void Status::MpLevelup()
{
    int oldMax = GetMaxMp();
    int newMax = oldMax * 2;          // 최대치 두 배 (일반 연산자)
    int increase = newMax - oldMax;   // 늘어난 양

    SetMaxMp(newMax);
    SetMp(GetMp() + increase);        // 현재값도 그만큼 늘림

    std::cout << "MP 레벨업! (현재 " << GetMp()
        << " / Max " << GetMaxMp() << ")\n";
}
