#include <iostream>
#include <limits>
#include "Status.h"

using std::cin;
using std::cout;
using std::endl;

int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "정수를 다시 입력하세요: ";
    }
    return x;
}

int main() {
    Status st; 

    // 1) HP, MP 입력 (둘 중 하나라도 50 이하 → 재입력)
    int hp, mp;
    while (true) {
        cout << "HP 입력 (50 초과): ";
        hp = readInt();
        cout << "MP 입력 (50 초과): ";
        mp = readInt();
        if (hp > 50 && mp > 50) break;
        cout << "[경고] HP와 MP는 각각 50 초과여야 합니다. 다시 입력하세요.\n";
    }

    // 최대값도 사용하므로 MaxHp/MaxMp는 입력값 이상으로 맞추자.
    st.SetMaxHp(hp); // 최소 50 초과 조건은 SetMaxHp에서도 체크됨
    st.SetMaxMp(mp);
    st.SetHp(hp);
    st.SetMp(mp);

    // 2) 공격력, 방어력 입력(둘 중 하나라도 0 이하 → 재입력)
    int ap, dp;
    while (true) {
        cout << "공격력(AP) 입력 (> 0): ";
        ap = readInt();
        cout << "방어력(DP) 입력 (> 0): ";
        dp = readInt();
        if (ap > 0 && dp > 0) break;
        cout << "[경고] 공격력/방어력은 모두 0보다 커야 합니다. 다시 입력하세요.\n";
    }
    st.SetAp(ap);
    st.SetDp(dp);

    // 3) 포션 세팅
    int hpp = 0, mpp = 0;
    st.SetPotion(5, &hpp, &mpp); 
    // 내부 상태도 동기화되어 있으므로, hpp/mpp는 굳이 안 써도 되지만 출력해볼 수 있음.
    cout << "초기 포션: HP " << hpp << "개, MP " << mpp << "개\n\n";

    // 4) 스탯 관리 시스템
    while (true) {
        cout << "===== 메뉴 =====\n";
        cout << "1. HP 회복(+20)\n";
        cout << "2. MP 회복(+20)\n";
        cout << "3. HP 강화(×2)\n";
        cout << "4. MP 강화(×2)\n";
        cout << "5. 공격 스킬 사용(MP -50)\n";
        cout << "6. 필살기 사용(MP 50% 소모)\n";
        cout << "7. 종료\n";
        cout << "선택: ";

        int sel = readInt();
        cout << "\n";

        if (sel == 7) {
            cout << "프로그램을 종료합니다.\n";
            break;
        }

        switch (sel) {
        case 1: // HP 포션
            st.UseHppotion();
            break;
        case 2: // MP 포션
            st.UseMppotion();
            break;
        case 3: // HP ×2
            st.HpLevelup();
            break;
        case 4: // MP ×2
            st.MpLevelup();
            break;
        case 5: { // MP -50
            int newMp = st.GetMp() - 50;
            if (newMp < 0) {
                cout << "MP가 부족합니다. (현재 " << st.GetMp() << ")\n";
            }
            else {
                st.SetMp(newMp);
                cout << "공격 스킬 사용! MP -50 (현재 " << st.GetMp() << ")\n";
            }
            break;
        }
        case 6: { 
            int cost = st.GetMp() /2; //현재 MP 50% 소모
            //int cost = st.GetMaxMp() / 2; // 최대 MP의 50% 이 방식이 조금더 자연스러운거 같음
            if (st.GetMp() < cost) {
                cout << "MP가 부족합니다. (현재 " << st.GetMp() << ")\n";
            }
            else {
                st.SetMp(st.GetMp() - cost);
                cout << "필살기 사용! MP -" << cost << " (현재 " << st.GetMp() << ")\n";
            }
            break;
        }
        default:
            cout << "잘못된 선택입니다.\n";
            break;
        }

        cout << "\n[현재 상태]\n";
        cout << "HP: " << st.GetHp() << " / " << st.GetMaxHp()
            << " | MP: " << st.GetMp() << " / " << st.GetMaxMp()
            << " | AP: " << st.GetAp() << " | DP: " << st.GetDp() << "\n";
        cout << "포션: HP " << st.GetHpPotion() << "개, MP " << st.GetMpPotion() << "개\n\n";
    }

    return 0;
}
