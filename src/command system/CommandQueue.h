#pragma once

#include <string>
#include <vector>

// Command lines waiting for execution.
// Binds, buttons and the console push here; the executor takes them
// once per frame.
class CommandQueue
{
public:

    void Push(std::string line);

    // Returns everything queued so far and empties the queue.
    std::vector<std::string> TakeAll();

    bool Empty() const;

private:

    std::vector<std::string> m_Lines;
};
