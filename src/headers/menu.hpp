#pragma once

enum class MenuAction { Start, Settings, Exit };

class Menu {
public:
  Menu();
  MenuAction run();

private:
  void draw();

  int selected = 0;
};

void greeter_screen();
