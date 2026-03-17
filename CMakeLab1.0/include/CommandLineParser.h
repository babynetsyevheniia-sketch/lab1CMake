#ifndef COMMAND_LINE_PARSER_H
#define COMMAND_LINE_PARSER_H

// ============================================================
// ВИПРАВЛЕНО: Парсер командного рядка для керування DEBUG
// ПРОБЛЕМА: Немає можливості вмикати/вимикати DEBUG
// РІШЕННЯ: Підтримка аргументів --log-level та --debug
// ============================================================
class CommandLineParser {
public:
    static void parse(int argc, char* argv[]);
};

#endif // COMMAND_LINE_PARSER_H
