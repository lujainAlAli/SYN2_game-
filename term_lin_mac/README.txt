THE DATA CENTER NEXT DOOR (Mac and Linux version)

BUILD (run inside this folder, the one that contains storyline/ and items/):
  Mac:    gcc main.c scenes.c helper.c -o game -lncurses
  Linux:  gcc main.c scenes.c helper.c -o game -lncursesw
          (needs: sudo apt install libncurses-dev)

RUN (from this same folder):
  ./game

TIPS
  - Make the terminal window at least 115 columns wide to see the news-article banners.
  - Press I at any choice to open an item.
  - The citations are in references.txt and the title banner is in title.txt.
  - Set SHOW_DEBUG to 1 in scenes.h to show the scene number and file at the top of each scene.
