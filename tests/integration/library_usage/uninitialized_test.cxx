// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <spd_logger/logging.h>

#include <csignal>

import std;

import nom.spd_logger;

#ifdef NDEBUG
int main()
{
    // This helper must never execute undefined logger misuse with assertions disabled.
    return 77;
}
#else
int main(int argc, char** argv)
{
    if (argc != 2)
        return 1;

    // An assertion must abort directly, rather than call std::terminate or throw.
    std::set_terminate([] { std::_Exit(3); });
    if (std::signal(SIGABRT, [](int) { std::_Exit(0); }) == SIG_ERR)
        return 4;
    nom::logger empty;
    try
    {
        const std::string_view operation{argv[1]};
        const auto level = nom::log_level::info;
        const auto location = nom::log_location::current();
        if (operation == "global")
            LINFO("global logging before initialization");
        else if (operation == "log")
            NOM_LOG(empty, level, "local logging before initialization");
        else if (operation == "direct")
            empty.log(level, location, "direct logging before initialization");
        else if (operation == "direct_formatted")
            empty.log(level, location, "direct message {}", 42);
        else if (operation == "prechecked")
            empty.log_prechecked_level(level, location, "prechecked logging before initialization");
        else if (operation == "prechecked_formatted")
            empty.log_prechecked_level(level, location, "prechecked message {}", 42);
        else if (operation == "set")
            nom::set_log_level(empty, level);
        else if (operation == "flush")
            nom::flush_logger(empty);
    }
    catch (...)
    {
        return 2;
    }
    return 1;
}
#endif
