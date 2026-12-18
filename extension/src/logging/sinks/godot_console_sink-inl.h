
#ifndef SPDLOG_HEADER_ONLY
#include "godot_console_sink.h"
#endif

#include "godot_cpp/variant/variant.hpp"
#include <godot_cpp/variant/utility_functions.hpp>

namespace spdlog {

namespace sinks {

namespace godot_sink_detail {

	/**
	* Convert one line of formatted log text to BBCode for print_rich.
	*
	* Wraps [color_start, color_end) in [color=<color>]...[/color] and, if escape is true,
	* replaces '[' with [lb] so the text prints literally. Offsets are within line (unescaped)
	* and must not exceed line.size(). An empty color or an empty range means no colour tags.
	*/
	inline std::string to_bbcode(const std::string &line, size_t color_start, size_t color_end,
		const std::string &color, bool escape) {
		const bool do_color = !color.empty() && color_end > color_start;

		std::string rich;
		rich.reserve(line.size() + 32);
		for (size_t i = 0; i < line.size(); ++i) {
			if (do_color && i == color_start) {
				rich += "[color=" + color + "]";
			}
			if (escape && line[i] == '[') {
				rich += "[lb]";
			} else {
				rich += line[i];
			}
			if (do_color && i + 1 == color_end) {
				rich += "[/color]";
			}
		}
		return rich;
	}
} // namespace godot_sink_detail

//template <typename ConsoleMutex>
//SPDLOG_INLINE stdout_sink_base<ConsoleMutex>::stdout_sink_base(FILE *file) :
//		mutex_(ConsoleMutex::mutex()), file_(file), formatter_(details::make_unique<spdlog::pattern_formatter>()) {}

/**
 * Method to set a color
 *
 * @param level a spdlog level
 * @param colour a Godot BBCode colour: a name ("yellow") or hex ("#ff8800")
 */
template <typename ConsoleMutex>
SPDLOG_INLINE void godot_out_sink<ConsoleMutex>::setColor(level::level_enum level, const std::string &color) {
	std::lock_guard<mutex_t> lock(this->mutex_);
	colors.at(level) = color;
}

/**
 * Method to set if colors are enabled
 *
 * @param enabled true if to be enabled, false otehrwise
 */
template <typename ConsoleMutex>
SPDLOG_INLINE void godot_out_sink<ConsoleMutex>::setColorsEnabled(const bool enabled) {
	std::lock_guard<mutex_t> lock(this->mutex_);
	colors_enabled = enabled;
}

/**
 * Method to set if BBCode in log text is escaped, so '[' prints literally
 *
 * @param escape true to escape, false to pass BBCode through to print_rich
 */
template <typename ConsoleMutex>
SPDLOG_INLINE void godot_out_sink<ConsoleMutex>::setEscapeBbcode(const bool escape) {
	std::lock_guard<mutex_t> lock(this->mutex_);
	escape_bbcode = escape;
}

template <typename ConsoleMutex>
SPDLOG_INLINE void godot_out_sink<ConsoleMutex>::log(const details::log_msg &msg) {
	std::lock_guard<mutex_t> lock(this->mutex_);
	msg.color_range_start = 0;
	msg.color_range_end = 0;
	memory_buf_t formatted;
	this->formatter_->format(msg, formatted);
	
	// Prevent Godot console from adding extra blank lines

	// Remove line breaks appended by spdlog formatters
	std::string log_str(formatted.data(), formatted.size());
	while (!log_str.empty() && (log_str.back() == '\n' || log_str.back() == '\r')) {
		log_str.pop_back();
	}

	const std::string &color = colors.at(static_cast<size_t>(msg.level));

	// Then split into lines and print each line separately
	std::stringstream stringStream(log_str);
	std::string line;
	while (std::getline(stringStream, line)) {
		const std::string rich = godot_sink_detail::to_bbcode(line, 0, line.size(), colors_enabled ? color : std::string(), escape_bbcode);
		godot::String godot_msg = rich.c_str();
		godot::UtilityFunctions::print_rich(godot_msg);
	}
	fwrite(formatted.data(), sizeof(char), formatted.size(), this->file_);
	fflush(this->file_);
}

template <typename ConsoleMutex>
SPDLOG_INLINE void godot_err_sink<ConsoleMutex>::log(const details::log_msg &msg) {
	std::lock_guard<mutex_t> lock(this->mutex_);
	memory_buf_t formatted;
	this->formatter_->format(msg, formatted);
	fwrite(formatted.data(), sizeof(char), formatted.size(), this->file_);
	fflush(this->file_);
}

//template <typename ConsoleMutex>
//SPDLOG_INLINE void stdout_sink_base<ConsoleMutex>::log(const details::log_msg &msg) {
//	std::lock_guard<mutex_t> lock(mutex_);
//	memory_buf_t formatted;
//	formatter_->format(msg, formatted);
//	fwrite(formatted.data(), sizeof(char), formatted.size(), file_);
//	fflush(file_); // flush every line to terminal
//}

// stdout sink
template <typename ConsoleMutex>
SPDLOG_INLINE godot_out_sink<ConsoleMutex>::godot_out_sink() : stdout_sink<ConsoleMutex>() {
	colors.at(level::trace) = "gray";
	colors.at(level::debug) = "cyan";
	colors.at(level::info) = "green";
	colors.at(level::warn) = "yellow";
	colors.at(level::err) = "red";
	colors.at(level::critical) = "magenta";
}

// stderr sink
template <typename ConsoleMutex>
SPDLOG_INLINE godot_err_sink<ConsoleMutex>::godot_err_sink() :
		stderr_sink<ConsoleMutex>() {}


//// stdout sink
//template <typename ConsoleMutex>
//SPDLOG_INLINE stdout_sink<ConsoleMutex>::stdout_sink() :
//		stdout_sink_base<ConsoleMutex>(stdout) {}
//
//// stderr sink
//template <typename ConsoleMutex>
//SPDLOG_INLINE stderr_sink<ConsoleMutex>::stderr_sink() :
//		stdout_sink_base<ConsoleMutex>(stderr) {}

} // namespace sinks

// factory methods
template <typename Factory>
SPDLOG_INLINE std::shared_ptr<logger> godot_out_logger_mt(const std::string &logger_name) {
	return Factory::template create<sinks::godot_out_sink_mt>(logger_name);
}

template <typename Factory>
SPDLOG_INLINE std::shared_ptr<logger> godot_out_logger_st(const std::string &logger_name) {
	return Factory::template create<sinks::godot_out_sink_st>(logger_name);
}

template <typename Factory>
SPDLOG_INLINE std::shared_ptr<logger> godot_err_logger_mt(const std::string &logger_name) {
	return Factory::template create<sinks::godot_err_sink_mt>(logger_name);
}

template <typename Factory>
SPDLOG_INLINE std::shared_ptr<logger> godot_err_logger_st(const std::string &logger_name) {
	return Factory::template create<sinks::godot_err_sink_st>(logger_name);
}
} // namespace spdlog
