#ifndef INPUT_STATE_HPP
#define INPUT_STATE_HPP

class InputState
{
public:
    static bool isDragInProgress() { return _dragInProgress; }
    static void setDragInProgress(bool inProgress) { _dragInProgress = inProgress; }

private:
    static bool _dragInProgress;
};

#endif
