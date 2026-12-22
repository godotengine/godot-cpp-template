#include "logger_factory.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>

/**
 * Godot Engine hook / method bindings for GDScript
 */
void LoggerFactory::_bind_methods() {
	ClassDB::bind_static_method("LoggerFactory", D_METHOD("createOrGetInstance"), &LoggerFactory::createOrGetInstance);
	ClassDB::bind_static_method("LoggerFactory", D_METHOD("deleteInstance"), &LoggerFactory::deleteInstance);
	ClassDB::bind_method(D_METHOD("get_logger", "name"), &LoggerFactory::get_logger);
}

/**
 * Static Method to Retrieve an Existing Logger Factory, or to create a New One
 *
 * @return scope the Logger Factory singleton
 */
LoggerFactory *LoggerFactory::createOrGetInstance() {
	std::lock_guard<std::mutex> lock(mutex);
	if (pinstance == nullptr) {
		pinstance = memnew(LoggerFactory);
		Engine::get_singleton()->register_singleton(StringName("LoggerFactory"), pinstance);
	}
	return pinstance;
}

/**
 * Static Method to Delete an Existing Timeline Event System
 */
void LoggerFactory::deleteInstance() {
	std::lock_guard<std::mutex> lock(mutex);
	if (pinstance != nullptr) {
		Engine::get_singleton()->unregister_singleton("LoggerFactory");
		memdelete(pinstance);
		pinstance = nullptr;
	}
}

/**
 * Internal Method to wrap a logger for GDScript
 *
 * @param logger the logger created by the factory to be wrapped
 */
Ref<SpdlogLogger> LoggerFactory::wrap_logger(std::shared_ptr<spdlog::logger> logger) {
	Ref<SpdlogLogger> wrapped;
	wrapped.instantiate();
	wrapped->set_logger(std::move(logger));
	return wrapped;
}

/**
 * Method to retrieve a logger for GDScript by name
 *
 * @return the wrapped logger created by the factory
 */
Ref<SpdlogLogger> LoggerFactory::get_logger(const String &name) {
	return wrap_logger(spdlog::get(name.utf8().get_data()));
}
