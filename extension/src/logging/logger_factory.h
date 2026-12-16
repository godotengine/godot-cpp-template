#pragma once

#ifndef LOGGER_FACTORY_H
#define LOGGER_FACTORY_H

#include "logger_lib.h"
#include "loggers/spdlog_logger.h"

using namespace godot;

///////////////////////////////////////////////////////////////////////////////
// Lazy accessors to avoid initialisation order issues. Loggers need to be
// resolved after spdlog_setup::from_file is called in register_types.cpp.
///////////////////////////////////////////////////////////////////////////////

/**
 * Lazy Instantiated Logger for Example
 */
inline std::shared_ptr<spdlog::logger> &root_logger() {
	static std::shared_ptr<spdlog::logger> logger;
	if (!logger) {
		logger = spdlog::get("root");
	}
	return logger;
}


/**
 * Logger Factory Singleton to Aid Logging in GDScript.
 */
class LoggerFactory : public Object {
	GDCLASS(LoggerFactory, Object)

private:
	// private static var to hold the instance
	inline static LoggerFactory *pinstance = nullptr;

	// mutex lock for thread safety when creating the singleton
	inline static std::mutex mutex;

protected:
	/**
	 * Singletons should not have a public constructor
	 */
	LoggerFactory() = default;

	/**
	 * Singletons should not have a public destructor
	 */
	~LoggerFactory() override = default;

	/**
	 * Godot Engine hook / method bindings for GDScript
	 */
	static void _bind_methods();

	/**
	 * Internal Method to wrap a logger for GDScript
	 *
	 * @param logger the logger created by the factory to be wrapped
	 */
	static Ref<SpdlogLogger> wrap_logger(std::shared_ptr<spdlog::logger> logger);

public:
	/**
	 * Singletons should not be cloneable.
	 */
	LoggerFactory(LoggerFactory &other) = delete;

	/**
	 * Static Method to Retrieve an Existing Logger Factory, or to create a New One
	 *
	 * @return scope the Logger Factory singleton
	 */
	static LoggerFactory *createOrGetInstance();

	/**
	 * Static Method to Delete an Existing Timeline Event System
	 */
	static void deleteInstance();

	/**
	 * Method to retrieve a logger for GDScript by name
	 *
	 * @return the wrapped logger created by the factory
	 */
	Ref<SpdlogLogger> get_logger(const String &name);
};

#endif
