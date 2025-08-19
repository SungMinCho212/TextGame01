#pragma once

class Status
{
public:
    enum StatIndex { Hp = 0, MaxHp, Mp, MaxMp, Ap, Dp, StatCount };

    Status();
    Status(int hp, int maxHp, int mp, int mxMp, int ap, int dp, int hpPotion = 5, int mpPosion = 5);

    int Get(StatIndex i) const;

    void SetHp(int v);
    void SetMaxHp(int v);

    void SetMp(int v);
    void SetMaxMp(int v);

    void SetAp(int v);
    void SetDp(int v);

    
    void SetPotion(int count, int* p_Hppotion, int* p_Mppotion);

    int GetHp() const { return Get(Hp); }
    int GetMaxHp() const { return Get(MaxHp); }

    int GetMp() const { return Get(Mp); }
    int GetMaxMp() const { return Get(MaxMp); }

    int GetAp() const { return Get(Ap); }
    int GetDp() const { return Get(Dp); }

    int GetHpPotion() const { return p_Hppotion; }
    int GetMpPotion() const { return p_Mppotion; }

    void UseHppotion();
    void UseMppotion();

    void HpLevelup(); 
    void MpLevelup(); 

private:
    int status[StatCount];
    int p_Hppotion;
    int p_Mppotion;

    static int Clamp(int v, int low, int hi);
    static int Max(int v);
};
