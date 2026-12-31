#include "../KhaiBao.h"

void HuyDuLieuThaoTac(ThaoTac& tt) {
    switch (tt.loai) {
        case THEM_MON: case XOA_MON: case SUA_MON:
            delete tt.mon;
            break;
        case THEM_LOP: case XOA_LOP: case SUA_LOP:
            delete tt.lop;
            break;
        case THEM_SV: case XOA_SV: case SUA_SV:
            delete tt.sv;
            break;
        case THEM_LTC: case XOA_LTC: case SUA_LTC:
            delete tt.ltc;
            break;
        case HUY_LOP:
            if (tt.huyLop) {
                delete[] tt.huyLop->dsMaLTC;
                delete tt.huyLop;
            }
            break;
        case KHONG_CO:
            break;
    }
    tt = ThaoTac{};
}

void PushUndo(StackUndo& stack, ThaoTac& tt) {
    if (tt.loai == KHONG_CO) return;
    stack.top = new NodeUndo{tt, stack.top};
    tt = ThaoTac{};
    if (++stack.soLuong <= MAXUNDO) return;

    NodeUndo* truocCuoi = stack.top;
    while (truocCuoi->next->next) truocCuoi = truocCuoi->next;
    HuyDuLieuThaoTac(truocCuoi->next->duLieu);
    delete truocCuoi->next;
    truocCuoi->next = nullptr;
    --stack.soLuong;
}

bool PopUndo(StackUndo& stack, ThaoTac& tt) {
    if (!stack.top || tt.loai != KHONG_CO) return false;
    NodeUndo* p = stack.top;
    tt = p->duLieu;
    stack.top = p->next;
    --stack.soLuong;
    delete p;
    return true;
}

void BoThaoTacDau(StackUndo& stack) {
    ThaoTac tt;
    if (PopUndo(stack, tt)) HuyDuLieuThaoTac(tt);
}

void GiaiPhongStackUndo(StackUndo& stack) {
    while (stack.top) BoThaoTacDau(stack);
}
