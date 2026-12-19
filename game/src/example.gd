extends Node


func _ready() -> void:
	var example := ExampleClass.new()
	example.print_type(example)
	
	var log := LoggerFactory.createOrGetInstance().get_logger("root")
	log.trace("t") 
	log.debug("d")
	log.info("i")
	log.warn("w")
	log.error("e")
	log.critical("c")
	log.info("[b]not bold[/b] [color=red]not red[/color]")
	log.info("héllo ✓ ünïcode")
	log.info("line one\nline two")
	log.info("line one\nline two")
