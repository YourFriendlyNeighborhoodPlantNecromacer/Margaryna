#ifndef INPUTCONTEXT_H
#define INPUTCONTEXT_H

struct InputContext
{
public:
    bool leftClick;
    bool rightClick;
    bool alternativeMode;
    bool shiftMode;
    bool controlMode;
    InputContext(bool leftClick=false, bool rightClick=false, bool alternativeMode=false, bool shiftMode=false, bool controlMode=false);
};

#endif // INPUTCONTEXT_H
