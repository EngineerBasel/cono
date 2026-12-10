#pragma once
#include <fstream>
#include <string>

bool is_empty(std::ifstream &input_file);
std::string get_string_input(const std::string &message,
                             const std::string &default_data = {});

typedef const char *color;

namespace Color {
constexpr color reset = "\033[0m";
constexpr color black = "\033[30m";
constexpr color red = "\033[31m";
constexpr color green = "\033[32m";
constexpr color yellow = "\033[33m";
constexpr color blue = "\033[34m";
constexpr color magenta = "\033[35m";
constexpr color cyan = "\033[36m";
constexpr color white = "\033[37m";
constexpr color bright_black = "\033[90m";
constexpr color bright_red = "\033[91m";
constexpr color bright_green = "\033[92m";
constexpr color bright_yellow = "\033[93m";
constexpr color bright_blue = "\033[94m";
constexpr color bright_magenta = "\033[95m";
constexpr color bright_cyan = "\033[96m";
constexpr color bright_white = "\033[97m";
} // namespace Color

enum MessageType { SUCCESS, ERROR, INFO, INPUT, WARNING, DEFAULT };
enum ExitType { EXITSUCCESS, EXITFAILURE };

class Print_Message {
public:
  Print_Message() = default;
  Print_Message(const std::string &message_text,
                MessageType message_type = MessageType::DEFAULT,
                bool exit = false, color message_color = Color::reset);
  ~Print_Message() = default;
  void set_message(const std::string &message_text);
  void set_type(MessageType message_type);
  void set_exit(bool exit);
  void set_color(color message_color);
  void print();
  void force_exit(ExitType exit_type = ExitType::EXITFAILURE);

private:
  std::string message_text;
  MessageType message_type;
  bool exit;
  color message_color;
};
