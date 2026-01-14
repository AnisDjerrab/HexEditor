#include <iostream>
#include <string>
#include <cstring>
#include <gtk/gtk.h>
// declare all the vte stuff
struct _VteTerminal;
typedef struct _VteTerminal VteTerminal;
typedef int VtePtyFlags;
typedef GSpawnFlags GSpawnFlags;
typedef void (*GSpawnChildSetupFunc)(gpointer data);
typedef void (*VteTerminalSpawnAsyncCallback)(VteTerminal* terminal, GPid pid, GError* error, gpointer user_data);
#define VTE_TERMINAL(obj) ((VteTerminal*)(obj))
#define VTE_PTY_DEFAULT 0
extern "C" GtkWidget* vte_terminal_new();
extern "C" void vte_terminal_spawn_async(VteTerminal*, VtePtyFlags, const char*, char**, char**, GSpawnFlags, GSpawnChildSetupFunc, gpointer, GDestroyNotify, int, GCancellable*, VteTerminalSpawnAsyncCallback, gpointer);

using namespace std;

VteTerminal* initTerminal(string shell, string WorkingDirectory) {
    char* path;
    if (shell.size() > 0) {
        path = new char[shell.size() + 1];
        strcpy(path, shell.c_str());
    } else {
        const char* defaultPath = "/bin/bash";
        path = new char[strlen(defaultPath) + 1];
        strcpy(path, defaultPath);
    }
    VteTerminal *Terminal;
    Terminal = VTE_TERMINAL(vte_terminal_new());
    static const char *argv_shell[] = { path, nullptr };
    vte_terminal_spawn_async(Terminal, VTE_PTY_DEFAULT, WorkingDirectory.c_str(), (char**)argv_shell, NULL, G_SPAWN_DEFAULT, NULL, NULL, NULL,  -1LL, NULL, NULL, NULL);
    delete[] path;
    return Terminal;
}

void activate(GtkApplication* app) {
    // create the window
    GtkWidget *window;
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Hex Editor");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 900);
    // declare veriable pointers
    GtkWidget *paned;
    GtkWidget *widget;
    GtkWidget *EditorTextView;
    GtkWidget *ScrolledTextView;
    GtkWidget *ScrolledTerminal;
    GtkWidget *TerminalGrid;
    GtkWidget *TerminalTopPanel;
    paned = gtk_paned_new(GTK_ORIENTATION_VERTICAL);
    // init editor
    EditorTextView = gtk_text_view_new();
    ScrolledTextView = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(ScrolledTextView), EditorTextView);
    gtk_paned_set_start_child(GTK_PANED(paned), ScrolledTextView);
    gtk_paned_set_resize_start_child(GTK_PANED(paned), TRUE);
    // init terminal grid
    TerminalGrid = gtk_grid_new();
    gtk_paned_set_end_child(GTK_PANED(paned), TerminalGrid);
    gtk_paned_set_resize_end_child(GTK_PANED(paned), TRUE);
    // init terminal top panel
    TerminalTopPanel = gtk_grid_new();
    gtk_widget_set_hexpand(TerminalTopPanel, TRUE);
    gtk_widget_set_vexpand(TerminalTopPanel, FALSE);
    gtk_widget_set_size_request(TerminalTopPanel, -1, 40);
    gtk_grid_attach(GTK_GRID(TerminalGrid), GTK_WIDGET(TerminalTopPanel), 0, 0, 1, 1);
    // init terminal
    auto Terminal = initTerminal("/bin/bash", "/home/anis");
    ScrolledTerminal = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(ScrolledTerminal), GTK_WIDGET(Terminal));
    gtk_widget_set_hexpand(ScrolledTerminal, TRUE);
    gtk_widget_set_vexpand(ScrolledTerminal, TRUE);
    gtk_grid_attach(GTK_GRID(TerminalGrid), GTK_WIDGET(ScrolledTerminal), 0, 1, 1, 1);
    // output evrything
    gtk_window_set_child(GTK_WINDOW(window), paned);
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

