#ifndef TASKBAR_TOOL_H
#define TASKBAR_TOOL_H

#include <godot_cpp/classes/ref_counted.hpp>

namespace godot {

class TaskBarTool : public RefCounted {
    GDCLASS(TaskBarTool, RefCounted)

protected:
    static void _bind_methods();

public:
    void hide_taskbar_icon_by_title(const String& partial_title);
};

} // namespace godot

#endif