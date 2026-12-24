#ifndef MYWINDOW
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/grid.h>
#include <gtkmm/label.h>
#include <gtkmm/window.h>
class MyWindow : public Gtk::Window {
private:
  std::array<Gtk::Button, 10> arrayGrid;
  Gtk::Button plus, minus, times, division, equal, clear, dot, openBracket,
      closedBracket;
  Gtk::Label lbl;
  Gtk::Entry ety;
  Gtk::Grid grid;
  Gtk::Box mainBox;
  void setupGrid();
  void on_enter();
  void on_clicked_num_btn(const Glib::ustring &x);
  void on_clear();

public:
  MyWindow();
};
#define MYWINDOW
#endif
