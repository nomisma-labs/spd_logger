// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <fmt/base.h>
#include <spd_logger/logging.h>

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
    std::set_terminate([] { std::_Exit(73); });
    const std::string_view mode = argv[1];

    const auto file_config = [](std::string path)
    { return nom::log_config{.file = nom::logfile_config{.path = std::move(path)}}; };
    const std::string path = argv[2];
    if (mode.starts_with("explicit_"))
    {
        nom::init_logger(nom::main_logger, file_config(path + ".main"));
        LINFO("buffered main record");
        nom::logger local{file_config(path)};
        int selections = 0;
        const auto select_logger = [&]() -> nom::logger&
        {
            if (++selections != 1)
                std::_Exit(4);
            if (mode == "explicit_lookup_error")
                throw std::runtime_error("lookup failed");
            return local;
        };
        if (mode == "explicit_lookup_error")
            NOM_LOG_FATAL(select_logger(), "unreachable {}", []() -> int { std::_Exit(5); }());

        NOM_LOG(local, nom::log_level::info, "pending record");
        if (mode == "explicit_format_error")
            NOM_LOG_FATAL(select_logger(), fmt::runtime("{:invalid}"), 42);
        NOM_LOG_FATAL(select_logger(), "local generation {}", 42);
    }

    nom::init_logger(nom::main_logger, file_config(path));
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
    if (mode == "literal")
        LFATAL("literal {braces}");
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
