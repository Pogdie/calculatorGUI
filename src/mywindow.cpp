#include "mywindow.h"
#include "engine.h"

void MyWindow::setupGrid() {
  grid.set_row_spacing(5);
  grid.set_column_spacing(5);
  openBracket.set_label("(");
  openBracket.signal_clicked().connect(
      [this]() { on_clicked_num_btn(openBracket.get_label()); });
  grid.attach(openBracket, 4, 1);
  closedBracket.set_label(")");
  closedBracket.signal_clicked().connect(
      [this]() { on_clicked_num_btn(closedBracket.get_label()); });
  grid.attach(closedBracket, 4, 2);
  dot.set_label(".");
  dot.signal_clicked().connect(
      [this]() { on_clicked_num_btn(dot.get_label()); });
  grid.attach(dot, 2, 3);
  plus.set_label("+");
  plus.signal_clicked().connect(
      [this]() { on_clicked_num_btn(plus.get_label()); });
  grid.attach(plus, 3, 2);
  times.set_label("*");
  times.signal_clicked().connect(
      [this]() { on_clicked_num_btn(times.get_label()); });
  grid.attach(times, 4, 0);
  division.set_label("/");
  division.signal_clicked().connect(
      [this]() { on_clicked_num_btn(division.get_label()); });
  grid.attach(division, 3, 0);
  minus.set_label("-");
  minus.signal_clicked().connect(
      [this]() { on_clicked_num_btn(minus.get_label()); });
  grid.attach(minus, 3, 1);
  equal.set_label("=");
  equal.signal_clicked().connect([this]() { on_enter(); });
  grid.attach(equal, 3, 3);
  clear.set_label("C");
  clear.signal_clicked().connect([this]() { on_clear(); });
  grid.attach(clear, 0, 3);
  arrayGrid[9].set_label("0");
  grid.attach(arrayGrid[9], 1, 3);
  for (int i{}; i < 9; ++i) {
    std::string digit{static_cast<char>(i + 1 + '0')};
    arrayGrid[i].set_label(digit);
    arrayGrid[i].set_expand(true);
    grid.attach(arrayGrid[i], i % 3, 2 - (i / 3));
  }
  for (auto &btn : arrayGrid) {
    btn.signal_clicked().connect(
        [this, &btn]() { on_clicked_num_btn(btn.get_label()); });
  }
}

void MyWindow::on_clear() {
  ety.set_text("");
  lbl.set_text("empty");
}

void MyWindow::on_clicked_num_btn(const Glib::ustring &x) {
  ety.set_text(ety.get_text() + x);
}

void MyWindow::on_enter() {
  lbl.set_text(std::to_string((calc(ety.get_text()))));
}

MyWindow::MyWindow() {
  setupGrid();
  lbl.set_text("empty");
  ety.signal_activate().connect([this]() { on_enter(); });
  mainBox.set_orientation(Gtk::Orientation::VERTICAL);
  mainBox.append(lbl);
  mainBox.append(ety);
  mainBox.append(grid);
  set_child(mainBox);
}
