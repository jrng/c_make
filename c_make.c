// C_MAKE_COMPILER_FLAGS = "-std=c99 -Wall -Wextra -pedantic"
#define C_MAKE_IMPLEMENTATION
#include "c_make.h"

C_MAKE_INFO(commands_info, configs_info)
{
    add_info(commands_info, StringLiteral("install"), StringLiteral("Run the install target on the given build directory."));
    add_info(commands_info, StringLiteral("check-readme"), StringLiteral("This compiles the examples from the README.md\nto see if they are working."));

    add_default_info(commands_info, configs_info);
}

C_MAKE_ENTRY(command, argument_count, arguments)
{
    if (strings_are_equal(command, COMMAND_BUILD))
    {
        Command cmd = CommandInit;

        const char *target_c_compiler = get_target_c_compiler();

        command_append(&cmd, target_c_compiler);
        command_append_command_line(&cmd, get_target_c_flags());
        command_append_default_compiler_flags(&cmd, get_build_type());

        if (!compiler_is_msvc(target_c_compiler))
        {
            command_append(&cmd, "-std=c99", "-Wall", "-Wextra", "-pedantic");
        }

        command_append_output_executable(&cmd, c_string_path_concat(get_build_path(), "c_make"), get_target_platform());
        command_append(&cmd, c_string_path_concat(get_source_path(), "c_make_wrapper.c"));
        command_append_default_linker_flags(&cmd, get_target_architecture());

        if ((get_target_platform() == PlatformWindows) && !compiler_is_msvc(target_c_compiler))
        {
            command_append(&cmd, "-lole32", "-loleaut32", "-ladvapi32");
        }

        c_make_log(LogLevelInfo, "compile 'c_make_wrapper'\n");
        command_run(&cmd, .no_reset = false);
    }
    else if (strings_are_equal(command, StringLiteral("check-readme")))
    {
        String readme;

        if (!read_entire_file(c_string_path_concat(get_source_path(), "README.md"), &readme))
        {
            set_failed(true);
            return;
        }

        size_t code_index = 0;

        const String code_start = StringLiteral("```c");
        const String code_end = StringLiteral("```");

        size_t index = string_find(readme, code_start);

        while (index < readme.count)
        {
            size_t advance = index + code_start.count;

            readme.count -= advance;
            readme.data += advance;

            string_split_left(&readme, '\n');

            index = string_find(readme, code_end);

            String code = readme;
            code.count = index;

            {
                const char *c_input = c_string_formated("readme%zu.c", code_index);
                const char *c_output = c_string_formated("readme%zu_c", code_index);

                write_entire_file(c_string_path_concat(get_build_path(), c_input), code);

                Command cmd = CommandInit;

                const char *target_c_compiler = get_target_c_compiler();

                command_append(&cmd, target_c_compiler);
                command_append_command_line(&cmd, get_target_c_flags());
                command_append_default_compiler_flags(&cmd, get_build_type());
                command_append(&cmd, c_string_concat("-I", get_source_path()));

                if (!compiler_is_msvc(target_c_compiler))
                {
                    command_append(&cmd, "-std=c99", "-Wall", "-Wextra", "-pedantic");
                }

                command_append_output_executable(&cmd, c_string_path_concat(get_build_path(), c_output), get_target_platform());
                command_append(&cmd, c_string_path_concat(get_build_path(), c_input));
                command_append_default_linker_flags(&cmd, get_target_architecture());

                if ((get_target_platform() == PlatformWindows) && !compiler_is_msvc(target_c_compiler))
                {
                    command_append(&cmd, "-lole32", "-loleaut32", "-ladvapi32");
                }

                c_make_log(LogLevelInfo, "compile '%s'\n", c_output);
                command_run(&cmd, .no_reset = false);
            }

            {
                const char *cpp_input = c_string_formated("readme%zu.cpp", code_index);
                const char *cpp_output = c_string_formated("readme%zu_cpp", code_index);

                write_entire_file(c_string_path_concat(get_build_path(), cpp_input), code);

                Command cmd = CommandInit;

                const char *target_cpp_compiler = get_target_cpp_compiler();

                command_append(&cmd, target_cpp_compiler);
                command_append_command_line(&cmd, get_target_cpp_flags());
                command_append_default_compiler_flags(&cmd, get_build_type());
                command_append(&cmd, c_string_concat("-I", get_source_path()));

                command_append_output_executable(&cmd, c_string_path_concat(get_build_path(), cpp_output), get_target_platform());
                command_append(&cmd, c_string_path_concat(get_build_path(), cpp_input));
                command_append_default_linker_flags(&cmd, get_target_architecture());

                if (!compiler_is_msvc(target_cpp_compiler))
                {
                    command_append(&cmd, "-Wall", "-Wextra", "-pedantic");
                }

                if ((get_target_platform() == PlatformWindows) && !compiler_is_msvc(target_cpp_compiler))
                {
                    command_append(&cmd, "-lole32", "-loleaut32", "-ladvapi32");
                }

                c_make_log(LogLevelInfo, "compile '%s'\n", cpp_output);
                command_run(&cmd, .no_reset = false);
            }

            code_index += 1;
            index = string_find(readme, code_start);
        }
    }
    else if (strings_are_equal(command, StringLiteral("install")))
    {
        copy_file(c_string_path_concat(get_build_path(), "c_make"), c_string_path_concat(get_install_prefix(), "bin", "c_make"));
    }
    else
    {
        handle_default_commands(command, argument_count, arguments);
    }
}
