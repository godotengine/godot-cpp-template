#pragma once

#ifndef SPDLOG_LOGGER_H
#define SPDLOG_LOGGER_H

#include <memory>

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/variant/string.hpp>

#include "../logger_lib.h"

using namespace godot;

/**
 * TODO: This is a skeleton, good enough for now, but still needs fleshing out
 *
 * A Wrapped Logger for GDScript
 *
 * TODO integrate Logger styling for godot specific handling / var arg message formatting if possible
 */
class SpdlogLogger : public RefCounted {
	GDCLASS(SpdlogLogger, RefCounted)

private:
	// logger pointer this object wraps for GDScript
	std::shared_ptr<spdlog::logger> logger;

protected:
	/**
	 * Godot Engine hook / method bindings for GDScript
	 */
	static void _bind_methods();

public:
	/**
	 * Default RefCounted NoArg Constructor
	 */
	SpdlogLogger() = default;

	/**
	 * Default RefCounted Destructor
	 */
	~SpdlogLogger() override = default;

	/**
	 * Method to set the pointer to the logger this object is wrapped, after instantiation
	 *
	 * @param p_logger the pointer to the spdlog logger
	 */
	void set_logger(std::shared_ptr<spdlog::logger> p_logger);

	/**
	 * Method to check whether the logger is valid
	 *
	 * @return true if the wrapped logger pointer is valid, false otherwise
	 */
	bool is_valid() const;

	/**
	 * TRACE Log Method
	 *
	 * Log at the most verbose level, providing micro - level details about code execution flow.
	 * 
	 * @param message message to log
	 */
	void trace(const String &message);

	/**
	 * DEBUG Log Method
	 *
	 * Log granular diagnostic information intended strictly for developers to diagnose and troubleshoot issues.
	 *
	 * @param message message to log
	 */
	void debug(const String &message);

	/**
	 * INFO Log Method
	 *
	 * Log general operational information to confirm the application is working as expected.
	 *
	 * @param message message to log
	 */
	void info(const String &message);

	/**
	 * WARN Log Method
	 *
	 * Log abnormal or unexpected event information.
	 *
	 * @param message message to log
	 */
	void warn(const String &message);

	/**
	 * ERROR Log Method
	 *
	 * Log a serious problem that occurred.
	 *
	 * @param message message to log
	 */
	void error(const String &message);

	/**
	 * CRITICAL Log Method
	 *
	 * Log Severe system failure, halt and catch fire.
	 *
	 * @param message message to log
	 */
	void critical(const String &message);
};

#endif
