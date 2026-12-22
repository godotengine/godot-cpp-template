#pragma once

//#ifndef GODOT_SPDLOG_SINK_H
//#define GODOT_SPDLOG_SINK_H

#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"

#include <spdlog/sinks/stdout_sinks.h>

#include <array>
#include <string>

namespace spdlog {

namespace sinks {

template <typename ConsoleMutex>
class godot_out_sink : public stdout_sink<ConsoleMutex> {
public:
	using mutex_t = typename stdout_sink_base<ConsoleMutex>::mutex_t;
	
	godot_out_sink();

	void log(const details::log_msg &msg) override;

	/**
	 * Method to set a color
	 *
	 * @param level a spdlog level
	 * @param colour a Godot BBCode colour: a name ("yellow") or hex ("#ff8800")
	 */
	void setColor(level::level_enum level, const std::string &color);

	/**
	 * Method to set if colors are enabled
	 *
	 * @param enabled true if to be enabled, false otehrwise
	 */
	void setColorsEnabled(bool enabled);

	/**
	 * Method to set if BBCode in log text is escaped, so '[' prints literally
	 *
	 * @param escape true to escape, false to pass BBCode through to print_rich
	 */
	void setEscapeBbcode(bool escape);
	
protected:
	// log level -> mapping
	std::array<std::string, level::n_levels> colors;

	// if log level colors are enabled
	bool colors_enabled = true;

	// if godot editor window bbcode is escaped
	bool escape_bbcode = true;
};

template <typename ConsoleMutex>
class godot_err_sink : public stderr_sink<ConsoleMutex> {
public:
	using mutex_t = typename stdout_sink_base<ConsoleMutex>::mutex_t;

	godot_err_sink();

	void log(const details::log_msg &msg) override;
};


using godot_out_sink_mt = godot_out_sink<details::console_mutex>;
using godot_out_sink_st = godot_out_sink<details::console_nullmutex>;

using godot_err_sink_mt = godot_err_sink<details::console_mutex>;
using godot_err_sink_st = godot_err_sink<details::console_nullmutex>;

} //namespace sinks

// factory methods
template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> godot_out_logger_mt(const std::string &logger_name);

template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> godot_out_logger_st(const std::string &logger_name);

template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> godot_err_logger_mt(const std::string &logger_name);

template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> godot_err_logger_st(const std::string &logger_name);

} //namespace spdlog

//#endif
#ifdef SPDLOG_HEADER_ONLY
#include "godot_console_sink-inl.h"
#endif
