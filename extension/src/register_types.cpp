#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "logging/logger_factory.h"
#include "logging/loggers/spdlog_logger.h"

#include "example_class.h"

#ifdef RR_NATIVE_TESTS
#include "../tests/native_test_runner.h"
#endif

using namespace godot;

void initialize_logging() {
	// Start with the Godot relative path to config file
	String godot_path = "res://resources/spdlogConfig.toml"; // TODO consider location

	// Then Convert it to an absolute OS path
	String absolute_path = ProjectSettings::get_singleton()->globalize_path(godot_path);

	try {
		// Read the config using the absolute path
		spdlog_setup::from_file(absolute_path.utf8().get_data());

		// Retrieve the root logger
		auto logger = spdlog::get("root");

		if (logger) {
			logger->info("spdlog successfully initialized"); // Confirm operation
		}
	} catch (const std::exception &e) {
		// Log a warning via Godot Engine Function
		UtilityFunctions::printerr("Failed to initialize spdlog: ", e.what());
	}
}

void initialize_gdextension_types(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	initialize_logging();

	// Logging Registration
	GDREGISTER_CLASS(SpdlogLogger)
	GDREGISTER_ABSTRACT_CLASS(LoggerFactory)

	// Example Registration
	GDREGISTER_CLASS(ExampleClass);

#ifdef RR_NATIVE_TESTS
	// Register and run the doctest cases under extension/tests (see NativeTests.gd)
	GDREGISTER_CLASS(NativeTestRunner)
#endif
}

void uninitialize_gdextension_types(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C"
{
	// Initialization
	GDExtensionBool GDE_EXPORT example_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
	{
		GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
		init_obj.register_initializer(initialize_gdextension_types);
		init_obj.register_terminator(uninitialize_gdextension_types);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}
