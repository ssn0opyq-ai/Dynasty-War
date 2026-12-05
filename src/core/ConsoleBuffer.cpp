#include "ConsoleBuffer.h"


ConsoleBuffer::ConsoleBuffer(size_t maxLines)
    : m_MaxLines(maxLines > 0 ? maxLines : 1)
{
}


void ConsoleBuffer::Add(const std::string& text)
{
    if (text.empty())
        return;

    std::lock_guard<std::mutex> lock(m_Mutex);

    std::string current;

    for (const char c : text)
    {
        if (c == '\n')
        {
            m_Lines.push_back(current);
            current.clear();
        }
        else if (c != '\r')
        {
            current += c;
        }
    }

    // The last line, unless the text ended with a line break.
    if (!current.empty())
        m_Lines.push_back(current);

    while (m_Lines.size() > m_MaxLines)
        m_Lines.pop_front();

    ++m_Revision;
}


void ConsoleBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_Mutex);

    m_Lines.clear();

    ++m_Revision;
}


std::string ConsoleBuffer::Join(size_t count) const
{
    std::lock_guard<std::mutex> lock(m_Mutex);

    size_t first = 0;

    if (count > 0 && count < m_Lines.size())
        first = m_Lines.size() - count;

    std::string result;

    for (size_t i = first; i < m_Lines.size(); ++i)
    {
        if (i > first)
            result += '\n';

        result += m_Lines[i];
    }

    return result;
}


size_t ConsoleBuffer::Size() const
{
    std::lock_guard<std::mutex> lock(m_Mutex);

    return m_Lines.size();
}


uint64_t ConsoleBuffer::Revision() const
{
    std::lock_guard<std::mutex> lock(m_Mutex);

    return m_Revision;
}
