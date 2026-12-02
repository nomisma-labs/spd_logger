// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <fmt/base.h>
#include <spd_logger/logging.h>

#include <cstdio>

import std;
import nom.spd_logger;

struct counted_value
{
    int* conversions;
};

int format_as(const counted_value& value)
{
    if (++*value.conversions != 1)
        std::_Exit(2);
    return 42;
}

int main(int argc, char** argv)
{
    if (argc != 3)
        return 1;
    static char buffer[4096];
    if (std::setvbuf(stderr, buffer, _IOFBF, sizeof(buffer)) != 0)
        return 1;
    std::set_terminate([] { std::_Exit(73); });
    const std::string_view mode = argv[1];
    if (mode == "uninitialized")
        LFATAL("literal {braces}");

    nom::init_logger(nom::main_logger, nom::log_config{.file = nom::logfile_config{.path = std::string(argv[2])}});
    LINFO("pending record");
    nom::set_log_level(nom::main_logger, nom::log_level::always);
    int evaluations = 0;
    int conversions = 0;
    const auto argument = [&]
    {
        if (++evaluations != 1)
            std::_Exit(3);
        return counted_value{&conversions};
    };
    if (mode == "formatted")
        LFATAL("generation {}", argument());
    if (mode == "value")
        LFATAL(argument());
    if (mode == "format_error")
        LFATAL(fmt::runtime("{:invalid}"), 42);
    if (mode == "argument_error")
        LFATAL("generation {}", []() -> int { throw std::runtime_error("argument failed"); }());
    if (mode == "unknown")
        LFATAL([]() -> int { throw 17; }());
    return 1;
}
