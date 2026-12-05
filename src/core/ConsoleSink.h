#pragma once

#include <memory>
#include <mutex>
#include <string>

#include <spdlog/sinks/base_sink.h>

#include "ConsoleBuffer.h"

// The bridge between spdlog and the console.
//
// Every log line is copied into the ConsoleBuffer. The console text
// shows it by running the console.get.out command.
//
//   spdlog -> ConsoleSink -> ConsoleBuffer -> console.get.out -> UIText
class ConsoleSink : public spdlog::sinks::base_sink<std::mutex>
{
public:

    explicit ConsoleSink(std::shared_ptr<ConsoleBuffer> buffer)
        : m_Buffer(std::move(buffer))
    {
    }

protected:

    void sink_it_(const spdlog::details::log_msg& msg) override
    {
        spdlog::memory_buf_t formatted;

        formatter_->format(msg, formatted);

        std::string line(formatted.data(), formatted.size());

        // The formatter ends every line with the platform line break.
        while (!line.empty() &&
            (line.back() == '\n' || line.back() == '\r'))
        {
            line.pop_back();
        }

        m_Buffer->Add(line);
    }

    void flush_() override
    {
    }

private:

    std::shared_ptr<ConsoleBuffer> m_Buffer;
};
