#include "utils.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>

bool is_empty(std::ifstream &input_file) {
  return input_file.peek() == std::ifstream::traits_type::eof();
}

std::string get_string_input(const std::string &message,
                             const std::string &default_data) {
  std::cout << message;
  std::string data;
  std::getline(std::cin, data);
  if (data.empty()) {
    return default_data;
  }
  return data;
}

static void print_default(const std::string &message, color message_color) {
  std::cerr << message_color << message;
}

static void print_error(const std::string &message, color message_color) {
  std::cerr << Color::bright_red << "[ERROR]: " << message_color << message
            << Color::reset << std::endl;
}

static void print_warning(const std::string &message, color message_color) {
  std::cout << Color::bright_yellow << "[WARNING]: " << message_color << message
            << Color::reset << std::endl;
}

static void print_success(const std::string &message, color message_color) {
  std::cout << Color::bright_green << "[SUCCESS]: " << message_color << message
            << Color::reset << std::endl;
}

static void print_info(const std::string &message, color message_color) {
  std::cout << Color::bright_cyan << "[INFO]: " << message_color << message
            << Color::reset << std::endl;
}

Print_Message::Print_Message(const std::string &message_text,
                             MessageType message_type, bool exit,
                             color message_color)
    : message_text(message_text), message_type(message_type), exit(exit),
      message_color(message_color) {}

void Print_Message::set_message(const std::string &message_text) {
  this->message_text = message_text;
}

void Print_Message::set_type(MessageType message_type) {
  this->message_type = message_type;
}

void Print_Message::set_exit(bool exit) { this->exit = exit; }

void Print_Message::set_color(color message_color) {
  this->message_color = message_color;
}

void Print_Message::print() {
  switch (this->message_type) {
  case MessageType::DEFAULT:
    print_default(this->message_text, this->message_color);
    break;
  case MessageType::ERROR:
    print_error(this->message_text, this->message_color);
    break;
  case MessageType::INFO:
    print_info(this->message_text, this->message_color);
    break;
  case MessageType::SUCCESS:
    print_success(this->message_text, this->message_color);
    break;
  case MessageType::WARNING:
    print_warning(this->message_text, this->message_color);
    break;
  default:
    print_default(this->message_text, this->message_color);
  }
  if (this->exit == true) {
    std::exit(EXIT_FAILURE);
  }
}

void Print_Message::force_exit(ExitType exit_type) { std::exit(exit_type); }