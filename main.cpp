#include "log.hpp"

void arglessNoReturn() {
    Log::trace(Log::Traceable{[] {}});
};

int arglessReturn() {
    return Log::trace(Log::Traceable{[] { return 1; }});
};

void argNoReturn(int arg) {
    Log::trace(Log::Traceable{[](int arg) {}}, 1);
};

int argReturn(int arg) {
    return Log::trace(Log::Traceable{[](int arg) { return arg * 2; }}, 1);
}

void nestedArglessNoReturn() {
    Log::trace(Log::Traceable{[] { arglessNoReturn(); }});
};

int nestedArglessReturn() {
    return Log::trace(Log::Traceable{[] { return arglessReturn(); }});
};

void nestedArgNoReturn(int arg) {
    Log::trace(Log::Traceable{[](int arg) { argNoReturn(arg * 2); }}, arg);
};

int nestedArgReturn(int arg) {
    return Log::trace(Log::Traceable{[](int arg) { return argReturn(arg * 2); }}, arg);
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
