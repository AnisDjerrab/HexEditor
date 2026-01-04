#include <iostream>
#include <gtk/gtk.h>
#include <vte/vte.h>

using namespace std;

void activate(GtkApplication* app) {
    GtkWidget *window;
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Hex Editor");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 500);
    GtkWidget *grid;
    GtkWidget *widget;
    GtkWidget *EditorTextView;
    GtkWidget *ConsoleTextView;
    grid = gtk_grid_new();
    gtk_window_set_child(GTK_WINDOW(window), grid);
    EditorTextView = gtk_text_view_new();
    ConsoleTextView = gtk_text_view_new();
    gtk_widget_set_hexpand(ConsoleTextView, true);
    gtk_widget_set_vexpand(ConsoleTextView, true);
    gtk_widget_set_hexpand(EditorTextView, true);
    gtk_widget_set_vexpand(EditorTextView, true);
    gtk_grid_attach(GTK_GRID(grid), EditorTextView, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), ConsoleTextView, 0, 1, 1, 1);
    gtk_window_present (GTK_WINDOW(window));
}

int main(int argc, char** argv) {
    // first : create the window
    GtkApplication* hexEditor;
    hexEditor = gtk_application_new("org.gtk.hexEditor", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(hexEditor, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(hexEditor), argc, argv);
    g_object_unref(hexEditor);
    return 0;
}

