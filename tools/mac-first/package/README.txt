A first small test for a Mac with an Apple processor
====================================================

What the test does
------------------
The program "first" asks macOS for a virtual machine with one virtual processor.
In that machine the program runs two tiny guests of our own, "hello" and "idregs".
The script "first.sh" prints everything that happens and keeps a copy in the file "first.txt".

The test needs no password and opens no network connection.
The script writes only into its own directory "mac-first".
Each guest has 10 seconds at most. The whole test should take a few seconds.
If macOS itself ends the program by force, macOS may keep a crash report in its own log folder. We do not expect that.
macOS may check a new program in its own way before the first start. That check belongs to macOS, not to the test.

How to run the test
-------------------
Open the program Terminal. Go to the folder that holds the file "mac-first.tar.gz". Then type three commands:

    tar -xzf mac-first.tar.gz
    cd mac-first
    bash first.sh

How the file came to the Mac matters
------------------------------------
1. The file came by "scp" or by a network share.
   macOS puts no mark on a file from scp, and normally none on a file from a share.
   The three commands above are enough. An example for scp, with your own names for MACHINE and FOLDER:

    scp MACHINE:FOLDER/mac-first.tar.gz .

2. The file came by a browser, by mail or by AirDrop.
   macOS then marks the file as "downloaded" and refuses to start an unknown program from the file.
   One command more takes the mark away. Type the command before the three commands:

    cd ~/Downloads
    xattr -d com.apple.quarantine mac-first.tar.gz

   The answer "No such xattr" is fine: the file had no mark.
   Safari may have made the file "mac-first.tar" of it. Then type "mac-first.tar" in both places: in the xattr command and in the tar command.
   Safari may also have unpacked the file already. Then the folder "mac-first" stands in Downloads, and these commands replace all others:

    cd ~/Downloads/mac-first
    xattr -dr com.apple.quarantine .
    bash first.sh

macOS may ask whether Terminal may open the folder Downloads. Please allow it, or move the file to your home folder first.

The script looks for the mark before the start. If the script finds the mark, the script stops and prints the commands to type.

What you should see
-------------------
First come the version of macOS, the name of the processor, the number of cores and the size of the memory.
Then come the lines of the first guest:

    hello at 0000000000000004
    loads 0000000000000090 ffffffffffffff90 00000000ffffff90
    psci 0000000000010001
    debug registers
    timer 000000000000001b 0000000000000005 0000000000000001 00000000000003ff
    end

After each guest comes a report of the monitor. The second guest prints 20 names with a number each, and "end".
A good test ends with these words:

    PASS: hello, line for line
    PASS: idregs, 20 registers
    PASS: the whole test

The lines that begin with INFO are for us only. An INFO line is never a failure.

What to send back
-----------------
Please send back the file "first.txt" from the directory "mac-first", also after a failure.
The file holds the version of macOS, the processor, the number of cores, the size of the memory and the lines above.
The test does not write your name or the name of your Mac into the file.

Afterwards
----------
You can delete the directory "mac-first" and the file "mac-first.tar.gz". Nothing else is left of the test.
