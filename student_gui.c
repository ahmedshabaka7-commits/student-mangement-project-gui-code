#include <gtk/gtk.h>
#include <stdlib.h>

/* run console logic */
void run_logic(GtkWidget *w, gpointer data)
{
    system("start student_logic.exe");
}

/* exit app */
void on_exit(GtkWidget *w, gpointer data)
{
    gtk_main_quit();
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window;
    GtkWidget *vbox;
    GtkWidget *title;

    GtkWidget *btn_add;
    GtkWidget *btn_display;
    GtkWidget *btn_search;
    GtkWidget *btn_files;
    GtkWidget *btn_maxmin;
    GtkWidget *btn_exit;

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Student Management System");
    gtk_window_set_default_size(GTK_WINDOW(window), 350, 400);
    gtk_container_set_border_width(GTK_CONTAINER(window), 15);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    title = gtk_label_new("Student Management System");
    gtk_box_pack_start(GTK_BOX(vbox), title, FALSE, FALSE, 5);

    btn_add     = gtk_button_new_with_label("Add Student");
    btn_display = gtk_button_new_with_label("Display Students");
    btn_search  = gtk_button_new_with_label("Search GPA");
    btn_files   = gtk_button_new_with_label("File Sizes");
    btn_maxmin  = gtk_button_new_with_label("Max & Min GPA");
    btn_exit    = gtk_button_new_with_label("Exit");

    gtk_box_pack_start(GTK_BOX(vbox), btn_add, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox), btn_display, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox), btn_search, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox), btn_files, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox), btn_maxmin, FALSE, FALSE, 2);
    gtk_box_pack_start(GTK_BOX(vbox), btn_exit, FALSE, FALSE, 2);

    /* all buttons run logic */
    g_signal_connect(btn_add,     "clicked", G_CALLBACK(run_logic), NULL);
    g_signal_connect(btn_display, "clicked", G_CALLBACK(run_logic), NULL);
    g_signal_connect(btn_search,  "clicked", G_CALLBACK(run_logic), NULL);
    g_signal_connect(btn_files,   "clicked", G_CALLBACK(run_logic), NULL);
    g_signal_connect(btn_maxmin,  "clicked", G_CALLBACK(run_logic), NULL);
    g_signal_connect(btn_exit,    "clicked", G_CALLBACK(on_exit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
