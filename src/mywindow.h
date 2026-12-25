#ifndef MYWINDOW
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/grid.h>
#include <gtkmm/label.h>
#include <gtkmm/window.h>
class MyWindow : public Gtk::Window {
private:
  std::array<Gtk::Button, 21> arrayGrid;
  Gtk::Label lblResult;
  Gtk::Entry entry;
  Gtk::Grid grid;
  Gtk::Box mainBox;
  void setupGrid();
  void on_enter();
  void on_clicked_gridButton(const Glib::ustring &x);
  void on_clicked_clear();
  void on_delete();
  void set_text_and_connect_and_attach(Gtk::Button &btn, const Glib::ustring &s,
                                       int collumn, int row);
  void set_text_and_attach(Gtk::Button &btn, const Glib::ustring &s,
                           int collumn, int row);

public:
  MyWindow();
};
#define MYWINDOW
#endif
