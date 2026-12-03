Scalos - The Amiga Desktop Replacement
======================================

Scalos is a desktop environment for classic AmigaOS 3. It
is an Open Source effort which is hosted at Sourceforge:
https://sourceforge.net/projects/scalos/

You can find a lot of information on its homepage:
http://scalos.noname.fr/

Please, use the ticket tracker at https://sourceforge.net/p/scalos/tickets/
to send any bug reports and feature requests.

Try to provide as much information about your configuration as possible
- *THIS IS IMPORTANT*.

General:
CPU, Graphics system, screen depth, enforcer/cyberguard hit log.

Specific:
Scalos prefs such as bob system type, what you have checked in
the "misc." options of the scalos prefs program etc. Anything you think
could be related to your problem.

Also, provide some means for us to contact you if the
bug is hard to re-create at our end also.



INSTALLATION
============

An installer script is included in the archive, and
should install all required files to the appropriate places. If you are
installing Scalos for the first time, a default configuration is installed, too.

To build the installer-ready OS3 release directory from the source tree, run
"make release". The package is created in "release/ScalosBeta"; copy this
directory to the Amiga and run "Install3.5_ScalosBeta" with the Amiga Installer
utility.

After installation, reboot and test away!

Due to unclear licensing conditions, we can not include the original Amiga
installer in this archive. It can be obtained from:

http://aminet.net/util/misc/Installer-43_3.lha

Here you can find some of the non-standard MUI MCCs required for Scalos Prefs:

http://main.aminet.net/dev/mui/MCC_Urltext.lha
http://main.aminet.net/dev/mui/MCC_Lamp.lha
http://mui.zerohero.se/mcc/MCC_Popxxx.lha
http://jabberwocky.amigaworld.de/downloads.php?id=30


If anything else is missing, do not hesitate to contact us
at Scalos@VFEmail.net !


If you display "%pr" processor information in the screen title bar, an
68040 processor is reported as "68040".

If you use non-English Scalos catalog, then please make sure you are using
the latest language catalog from the website. Currently, only the French
and German catalogs are continously kept up-to-date.


Installation on OS3.0 or OS3.1 machines
---------------------------------------
We strongly recommend that you install the improved ilbm.datatype from
Aminet, or a more recent version:

http://aminet.net/util/dtype/ilbmdt44.lha


HISTORY
=======

See the separate combined "History" file. It contains both main Scalos, 
prefs programs, and datatype sub-system history.

To find out what has been updated since this release please consult the
version history section of http://news.scalos.noname.fr



LICENSE
=======

The components of Scalos are released under various Open Source licenses.
See file "LEGAL" for details.



The Scalos Team
[Scalos@VFEmail.net]
