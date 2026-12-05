#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <mutex>
#include <string>

// Lines of the console output.
//
// Everything written through spdlog arrives here (see ConsoleSink),
// and the console text reads it with the console.get.out command.
// Thread safe: a log line may come from any thread.
class ConsoleBuffer
{
public:

    explicit ConsoleBuffer(size_t maxLines = 300);

    // '\n' starts a new line. The oldest lines are dropped
    // when there are more than maxLines.
    void Add(const std::string& text);

    void Clear();

    // The last 'count' lines joined with '\n' (0 = all of them).
    std::string Join(size_t count = 0) const;

    size_t Size() const;

    // Grows with every Add and Clear.
    uint64_t Revision() const;

private:

    mutable std::mutex m_Mutex;

    std::deque<std::string> m_Lines;

    size_t m_MaxLines;

    uint64_t m_Revision = 0;
};
