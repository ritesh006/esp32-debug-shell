idf_component_register(
    SRCS "main.c"
         "cli/cli.c"
         "cli/cli_commands.c"
         "cli/cli_utils.c"
    INCLUDE_DIRS "."
                 "cli"
)
