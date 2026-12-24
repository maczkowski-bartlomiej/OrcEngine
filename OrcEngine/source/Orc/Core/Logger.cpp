#include "Core/Logger.hpp"

#include <array>
#include <exception>
#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

#include <fmt/format.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include "Core/Debug.hpp"

namespace orc {

namespace {

constexpr std::array<std::string_view, 7> LEVEL_NAMES{{"TRACE", "DEBUG", "INFO", "WARNING", "ERROR", "FATAL", "OFF"}};

std::shared_ptr<spdlog::logger> logger;

class CapitalizedLevelNamesFormatter : public spdlog::custom_flag_formatter
{
public:
	void format(const spdlog::details::log_msg& message, const std::tm&, spdlog::memory_buf_t& destination) override
	{
		std::string_view name = LEVEL_NAMES[static_cast<size_t>(message.level)];

		destination.append(name.data(), name.data() + name.size());
	}

	std::unique_ptr<spdlog::custom_flag_formatter> clone() const override
	{
		return spdlog::details::make_unique<CapitalizedLevelNamesFormatter>();
	}
};

}

void Logger::init(const FilePath& logPath)
{
	try
	{
		if (logPath.has_parent_path())
		{
			std::filesystem::create_directories(logPath.parent_path());
		}

		std::vector<spdlog::sink_ptr> sinks{
			std::make_shared<spdlog::sinks::stdout_color_sink_mt>(),
			std::make_shared<spdlog::sinks::basic_file_sink_mt>(logPath.string(), true)};

		std::string pattern = "[%H:%M:%S %s:%#] [%^%*%$] %v";

		auto formatter = std::make_unique<spdlog::pattern_formatter>();
		formatter->add_flag<CapitalizedLevelNamesFormatter>('*').set_pattern(pattern);

		sinks[0]->set_formatter(formatter->clone());
		sinks[1]->set_formatter(formatter->clone());

		logger = std::make_shared<spdlog::logger>("ENGINE", sinks.begin(), sinks.end());
		logger->set_level(spdlog::level::info);
		logger->flush_on(spdlog::level::level_enum::info);

		logger->set_error_handler([](const std::string& msg) { logger->error("Tried to pass invalid arguments to Logger: {}", msg); });
	}
	catch (const std::exception& exception)
	{
		ORC_FATAL("Failed to initialize Logger: {}", exception.what());
	}
}

void Logger::deinit()
{
	flush();
	logger.reset();
	spdlog::shutdown();
}

void Logger::flush()
{
	if (logger)
	{
		logger->flush();
	}
}

void Logger::logImpl(Level level, std::source_location sourceLocation, fmt::string_view format, fmt::format_args args)
{
	log(level, sourceLocation.file_name(), static_cast<int32_t>(sourceLocation.line()), sourceLocation.function_name(), fmt::vformat(format, args));
}

void Logger::log(Level level, const char* file, int32_t line, const char* function, std::string_view message)
{
	const spdlog::source_loc location{
		file ? file : "",
		line,
		function ? function : ""};

	// Before init and after deinit the message goes to stderr, so that the reason of a fatal error is never lost
	if (!logger)
	{
		std::cerr << fmt::format("[{}:{}] [{}] {}\n", location.filename, location.line, LEVEL_NAMES[static_cast<size_t>(level)], message) << std::flush;
		return;
	}

	logger->log(location, static_cast<spdlog::level::level_enum>(level), message);
}

}
