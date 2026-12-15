Compilation instructions: gcc -Wall -Wextra minifs.c -o minifs

Create:$ ./minifs create portal.img
terminal should display:MiniFS image Created: portal.img

add:$ ./minifs add portal.img notes.txt
terminal should display:Added notes.txt (n bytes)

list:$ ./minifs list portal.img
terminal should display: Filename                      Size     Offset
			 ---------------------------------------------
                         notes.txt                       39        716	

extract:$ ./minifs extract portal.img notes.txt recovered.txt
terminal should display: Extracted notes.txt to recovered.txt
