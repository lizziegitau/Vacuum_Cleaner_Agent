@echo off
echo Compiling GLUI library...

set GCC=C:\winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r3\mingw32\bin\g++.exe
set AR=C:\winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r3\mingw32\bin\ar.exe

%GCC% -c include/glui.cpp -o include/glui.o
%GCC% -c include/glui_bitmap_img_data.cpp -o include/glui_bitmap_img_data.o
%GCC% -c include/glui_bitmaps.cpp -o include/glui_bitmaps.o
%GCC% -c include/glui_button.cpp -o include/glui_button.o
%GCC% -c include/glui_column.cpp -o include/glui_column.o
%GCC% -c include/glui_control.cpp -o include/glui_control.o
%GCC% -c include/glui_edittext.cpp -o include/glui_edittext.o
%GCC% -c include/glui_node.cpp -o include/glui_node.o
%GCC% -c include/glui_panel.cpp -o include/glui_panel.o
%GCC% -c include/glui_radio.cpp -o include/glui_radio.o
%GCC% -c include/glui_rollout.cpp -o include/glui_rollout.o
%GCC% -c include/glui_spinner.cpp -o include/glui_spinner.o
%GCC% -c include/glui_statictext.cpp -o include/glui_statictext.o
%GCC% -c include/glui_string.cpp -o include/glui_string.o
%GCC% -c include/glui_window.cpp -o include/glui_window.o
%GCC% -c include/glui_filebrowser.cpp -o include/glui_filebrowser.o
%GCC% -c include/glui_list.cpp -o include/glui_list.o
%GCC% -c include/glui_scrollbar.cpp -o include/glui_scrollbar.o

echo Creating library archive...
%AR% rcs lib/libglui_new.a include/*.o

echo Done! New library created at lib/libglui_new.a
pause