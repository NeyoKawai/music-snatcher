#pragma once

enum class MenuAction { Start, Settings, MusicList, Exit };

class Menu {
public:
  Menu();
  void draw();
  MenuAction run();

private:
  int selected = 0;
};

MenuAction greeter_screen();
void open_music_list();
