#include "mywindow.h"
#include "engine.h"
#include "glibmm/ustring.h"
#include "gtkmm/button.h"

void MyWindow::setupGrid() {
  grid.set_row_spacing(5);
  grid.set_column_spacing(5);
  for (int i{}; i < 9; ++i) {
    std::string digit{static_cast<char>(i + 1 + '0')};
    set_text_and_connect_and_attach(arrayGrid[i], digit, i % 3, 3 - (i / 3));
    arrayGrid[i].set_expand(true);
  }
  set_text_and_connect_and_attach(arrayGrid[12], "+", 3, 4);
  set_text_and_connect_and_attach(arrayGrid[13], "-", 3, 3);
  set_text_and_connect_and_attach(arrayGrid[14], "*", 3, 2);
  set_text_and_connect_and_attach(arrayGrid[15], "/", 3, 1);
  set_text_and_connect_and_attach(arrayGrid[10], "0", 0, 4);
  set_text_and_connect_and_attach(arrayGrid[11], ".", 1, 4);
  set_text_and_connect_and_attach(arrayGrid[16], "(", 1, 0);
  set_text_and_connect_and_attach(arrayGrid[17], ")", 2, 0);
  set_text_and_attach(arrayGrid[18], "C", 0, 0);
  arrayGrid[18].signal_clicked().connect([this]() { on_clicked_clear(); });
  set_text_and_attach(arrayGrid[19], "Del", 3, 0);
  arrayGrid[19].signal_clicked().connect([this]() { on_delete(); });
  set_text_and_attach(arrayGrid[20], "=", 2, 4);
  arrayGrid[20].signal_clicked().connect([this]() { on_enter(); });
}

void MyWindow::on_clicked_clear() {
  entry.set_text("");
  lblResult.set_text("empty");
}

void MyWindow::on_clicked_gridButton(const Glib::ustring &x) {
  entry.set_text(entry.get_text() + x);
}

void MyWindow::on_enter() {
  try {
    lblResult.set_text(std::to_string((calc(entry.get_text()))));
  } catch (std::exception &e) {
    lblResult.set_text(e.what());
  }
}

MyWindow::MyWindow() {
  setupGrid();
  lblResult.set_text("empty");
  entry.signal_activate().connect([this]() { on_enter(); });
  mainBox.set_orientation(Gtk::Orientation::VERTICAL);
  mainBox.append(lblResult);
  mainBox.append(entry);
  mainBox.append(grid);
  set_child(mainBox);
}

void MyWindow::set_text_and_connect_and_attach(Gtk::Button &btn,
                                               const Glib::ustring &s,
                                               int column, int row) {
  btn.set_label(s);
  grid.attach(btn, column, row);
  btn.signal_clicked().connect(
      [this, &btn]() { on_clicked_gridButton(btn.get_label()); });
}

void MyWindow::set_text_and_attach(Gtk::Button &btn, const Glib::ustring &s,
                                   int column, int row) {
  btn.set_label(s);
  grid.attach(btn, column, row);
}

void MyWindow::on_delete() {
  if (entry.get_text().empty())
    return;
  std::string s{entry.get_text()};
  s.pop_back();
  entry.set_text(s);
}
