#include <gtkmm/application.h>
#include <mywindow.h>

int main(int argc, char *argv[]) {
  auto app = Gtk::Application::create("org.wow.com");
  app->make_window_and_run<MyWindow>(argc, argv);
}
