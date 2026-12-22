#include "spdlog_logger.h"

/**
 * Godot Engine hook / method bindings for GDScript
 */
void SpdlogLogger::_bind_methods() {
	ClassDB::bind_method(D_METHOD("is_valid"), &SpdlogLogger::is_valid);
	ClassDB::bind_method(D_METHOD("trace", "message"), &SpdlogLogger::trace);
	ClassDB::bind_method(D_METHOD("debug", "message"), &SpdlogLogger::debug);
	ClassDB::bind_method(D_METHOD("info", "message"), &SpdlogLogger::info);
	ClassDB::bind_method(D_METHOD("warn", "message"), &SpdlogLogger::warn);
	ClassDB::bind_method(D_METHOD("error", "message"), &SpdlogLogger::error);
	ClassDB::bind_method(D_METHOD("critical", "message"), &SpdlogLogger::critical);
}

/**
 * Method to set the pointer to the logger this object is wrapped, after instantiation
 *
 * @param p_logger the pointer to the spdlog logger
 */
void SpdlogLogger::set_logger(std::shared_ptr<spdlog::logger> p_logger) {
	logger = std::move(p_logger);
}

/**
 * Method to check whether the logger is valid
 *
 * @return true if the wrapped logger pointer is valid, false otherwise
 */
bool SpdlogLogger::is_valid() const {
	return logger != nullptr;
}

/**
 * TRACE Log Method
 *
 * Log at the most verbose level, providing micro - level details about code execution flow.
 *
 * @param message message to log
 */
void SpdlogLogger::trace(const String &message) {
	if (logger) {
		logger->trace(message.utf8().get_data());
	}
}

/**
 * DEBUG Log Method
 *
 * Log granular diagnostic information intended strictly for developers to diagnose and troubleshoot issues.
 *
 * @param message message to log
 */
void SpdlogLogger::debug(const String &message) {
	if (logger) {
		logger->debug(message.utf8().get_data());
	}
}

/**
 * INFO Log Method
 *
 * Log general operational information to confirm the application is working as expected.
 *
 * @param message message to log
 */
void SpdlogLogger::info(const String &message) {
	if (logger) {
		logger->info(message.utf8().get_data());
	}
}

/**
 * WARN Log Method
 *
 * Log abnormal or unexpected event information.
 *
 * @param message message to log
 */
void SpdlogLogger::warn(const String &message) {
	if (logger) {
		logger->warn(message.utf8().get_data());
	}
}

/**
 * ERROR Log Method
 *
 * Log a serious problem that occurred.
 *
 * @param message message to log
 */
void SpdlogLogger::error(const String &message) {
	if (logger) {
		logger->error(message.utf8().get_data());
	}
}

/**
 * CRITICAL Log Method
 *
 * Log Severe system failure, halt and catch fire.
 *
 * @param message message to log
 */
void SpdlogLogger::critical(const String &message) {
	if (logger) {
		logger->critical(message.utf8().get_data());
	}
}
