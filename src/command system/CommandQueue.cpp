#include "CommandQueue.h"

#include <utility>


void CommandQueue::Push(std::string line)
{
    m_Lines.push_back(std::move(line));
}


std::vector<std::string> CommandQueue::TakeAll()
{
    std::vector<std::string> lines;

    lines.swap(m_Lines);

    return lines;
}


bool CommandQueue::Empty() const
{
    return m_Lines.empty();
}
