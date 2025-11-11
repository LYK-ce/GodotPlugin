extends Node


func _ready() -> void:
	call_deferred("hidetaskbar")
	
	
func hidetaskbar():
	var example := TaskBarTool.new()

	await get_tree().create_timer(0.5).timeout
	example.hide_taskbar_icon_by_title('godot')
