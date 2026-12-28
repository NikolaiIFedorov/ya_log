#include "log.hpp"

void arglessNoReturn() {
    Log::trace()([] {});
};

int arglessReturn() {
    return Log::trace()([] { return 1; });
};

void argNoReturn(int arg) {
    return Log::trace()([](int arg) {}, arg);
};

int argReturn(int arg) {
    return Log::trace()([](int arg) { return arg * 2; }, arg);
}

void nestedArglessNoReturn() {
    Log::trace()(arglessNoReturn);
};

int nestedArglessReturn() {
    return Log::trace()([] { return arglessReturn(); });
};

void nestedArgNoReturn(int arg) {
    Log::trace()([](int arg) { argNoReturn(arg); }, arg * 2);
};

int nestedArgReturn(int arg) {
    return Log::trace()([](int arg) { return argReturn(arg); }, arg * 2);
}

int main() {
    arglessNoReturn();
    arglessReturn();
    argNoReturn(1);
    argReturn(1);
    nestedArglessNoReturn();
    nestedArglessReturn();
    nestedArgNoReturn(1);
    nestedArgReturn(1);
};
