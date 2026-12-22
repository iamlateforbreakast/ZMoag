#include "Mmi.h"
#include "MmiFileDialog.h"
#include "../logger/Logger.h"

extern Logger *log;
extern string home_directory;

Mmi::Mmi(int argc, char *argv[])
{
   gtk_init (&_argc, &_argv);

   top_window = gtk_window_new (GTK_WINDOW_TOPLEVEL);
   gtk_widget_set_usize (GTK_WIDGET (top_window), MMI_WIDTH, MMI_HEIGHT);
   gtk_window_set_title (GTK_WINDOW (top_window), MMI_TITLE);

   vbox = gtk_vbox_new (FALSE, 0);
   gtk_container_add (GTK_CONTAINER (top_window), vbox);
   gtk_widget_show (vbox);

   menu_bar = new MmiMenuBar();
   gtk_box_pack_start (GTK_BOX (vbox), menu_bar->get_widget(), FALSE, FALSE, 3);
   gtk_widget_show (menu_bar->get_widget());

   hbox = gtk_hbox_new(FALSE, 0);
   gtk_container_add (GTK_CONTAINER (vbox), hbox);
   gtk_widget_show (hbox);

   view = new MmiView();
   gtk_box_pack_start (GTK_BOX (hbox), view->get_widget(), FALSE, FALSE, 2);
   gtk_widget_show (view->get_widget());

   side_panel = new MmiToolBar();
   gtk_box_pack_start (GTK_BOX (hbox), side_panel->get_widget(),FALSE,FALSE, 2);
   gtk_widget_show (side_panel->get_widget());

   gtk_box_pack_start (GTK_BOX (vbox), hbox, FALSE, FALSE, 3);

   status_bar = new MmiStatusBar();
   gtk_widget_show (status_bar->get_widget());
   gtk_box_pack_end (GTK_BOX (vbox), status_bar->get_widget(), TRUE, TRUE, 3);

   gtk_signal_connect (GTK_OBJECT (top_window), "delete_event",
                        (GtkSignalFunc) gtk_main_quit, NULL);
   gtk_signal_connect (GTK_OBJECT (view->get_widget()), "button_press_event", 
                        (GtkSignalFunc) &Mmi::select,(gpointer)this);
   gtk_signal_connect (GTK_OBJECT (menu_bar->get_load_item()), "activate", 
                        (GtkSignalFunc) &Mmi::load,(gpointer)this);
   gtk_signal_connect (GTK_OBJECT (menu_bar->get_save_item()), "activate", 
                        (GtkSignalFunc) &Mmi::save,(gpointer)this);
   gtk_signal_connect (GTK_OBJECT (menu_bar->get_quit_item()), "activate", 
                        (GtkSignalFunc) &Mmi::quit,(gpointer)this);
												   
   gtk_widget_show (top_window);

   map = new Map();
   map->load("H:/projects/zemoag/maps/simple.map");
   map->resizeViewport(view->width(),view->height());
   
    
   timer=gtk_timeout_add(MMI_UPDATE_PERIOD,updt,this);
}

Mmi::~Mmi()
{
}

void Mmi::update()
{
   view->update(map);
   side_panel->update(map->getViewportPosX(),map->getViewportPosY(),
                      map->getUnitList());
}

void Mmi::quit(gpointer data)
{
   log->info("Quit\n");
   gtk_timeout_remove(((Mmi*)data)->timer);
   gtk_main_quit();
}

void Mmi::save(GtkWidget *widget, gpointer data)
{
   MmiFileDialog dialog;
   
   string f = dialog.getSaveFileName("H:\\projects\\zemoag\\savegames\\", 
                                     "*.map", ((Mmi*)data)->top_window);
   if ( !f.empty() )
   {
      ((Mmi*)data)->map->save(f.c_str());
      log->info("Saved %s\n", f.c_str());
   }
}

void Mmi::load(GtkWidget *widget, gpointer data)
{
   MmiFileDialog dialog;
   
   string f = dialog.getOpenFileName("H:\\projects\\zemoag\\savegames\\", 
                                     "*.map", ((Mmi*)data)->top_window);
   if ( !f.empty() )
   {
      gtk_timeout_remove(((Mmi*)data)->timer);
      delete ((Mmi*)data)->map;
      ((Mmi*)data)->map = new Map();
      int a = ((Mmi*)data)->map->load(f.data());
      if (a!=0)
      {
         //QMessageBox::information(top_window, "Error", "Cannot load Map");
         /*dialog = gtk_message_dialog_new (main_application_window,
                                  GTK_DIALOG_DESTROY_WITH_PARENT,
                                  GTK_MESSAGE_ERROR,
                                  GTK_BUTTONS_CLOSE,
                                  "Error loading file 's': s",
                                  filename, g_strerror (errno));
          gtk_dialog_run (GTK_DIALOG (dialog));
          gtk_widget_destroy (dialog);*/
      }
      else
      {
         log->info("Loaded %s %d %d\n",f.data(),((Mmi*)data)->view->width(),((Mmi*)data)->view->height());
         ((Mmi*)data)->map->resizeViewport(((Mmi*)data)->view->width(),((Mmi*)data)->view->height());
         ((Mmi*)data)->timer = gtk_timeout_add(MMI_UPDATE_PERIOD,updt,((Mmi*)data));
      }
   }
}

void Mmi::select(GtkWidget *widget,GdkEventButton *event, gpointer data)
{
   ((Mmi*)data)->map->selectFromViewport(event->x,event->y);
}

void Mmi::main()
{
   log->info("Starting main loop\n");
   gtk_main();
}

gint updt(gpointer data)
{
   ((Mmi*)data)->update();
}
