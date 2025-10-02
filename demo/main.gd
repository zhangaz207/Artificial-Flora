extends Node3D

func _ready() :
	$FreeLookCamera.position = $Camera3D.position
	$FreeLookCamera.rotation = $Camera3D.rotation
	$FreeLookCamera.set_current(true)
