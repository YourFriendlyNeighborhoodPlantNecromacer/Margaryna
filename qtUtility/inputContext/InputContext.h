#ifndef INPUTCONTEXT_H
#define INPUTCONTEXT_H

struct InputContext
{
public:
    bool isShiftPressed;
    bool isCtrlPressed;
    //bool isZPressed;
    InputContext(bool isShiftPressed=false, bool isCtrlPressed=false);
};

#endif // INPUTCONTEXT_H
