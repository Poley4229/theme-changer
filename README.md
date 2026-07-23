Comments and uncomments files based on sections specified in file,
to make it easier to swap parts of config files without having a
different file per theme per program that will need to be kept up
to date with each other. Also stops you from having to swap out
each file for every program used for your theme when you want to
which themes.

Examples:

With this Polybar config:

	[colors]
	# @@section=candy@@
	background = #2d1728
	foreground = #fff5fb
	primary = #ff91d0
	accent = #ffc1ea
	urgent = #ff6fae
	disabled = #c08aaa
	# @@end@@
	
	# @@section=blue@@
	background = #991e1e2e
	foreground = #89b4fa
	primary = #89b4fa
	accent = #f5c2e7
	urgent = #f38ba8
	disabled = #6c7086
	# @@end@@
You can run this command:

	theme-changer blue --file ~/.config/polybar/config.ini
And it will comment out the "candy" section and uncomment the blue (already uncommented in this example)

Giving you this:

	# @@section=candy@@
	#background = #2d1728
	#foreground = #fff5fb
	#primary = #ff91d0
	#accent = #ffc1ea
	#urgent = #ff6fae
	#disabled = #c08aaa
	# @@end@@
	
	# @@section=blue@@
	background = #991e1e2e
	foreground = #89b4fa
	primary = #89b4fa
	accent = #f5c2e7
	urgent = #f38ba8
	disabled = #6c7086
	# @@end@@
Everything inside of any section but the "blue" is commented out.

You can then run this command:

	theme-changer candy --file ~/.config/polybar/config.ini
Giving you this:

	# @@section=candy@@
	background = #2d1728
	foreground = #fff5fb
	primary = #ff91d0
	accent = #ffc1ea
	urgent = #ff6fae
	disabled = #c08aaa
	# @@end@@
	
	# @@section=blue@@
	#background = #991e1e2e
	#foreground = #89b4fa
	#primary = #89b4fa
	#accent = #f5c2e7
	#urgent = #f38ba8
	#disabled = #6c7086
	# @@end@@
It has commented out "blue" and uncommented "candy".
You can do this with any number of sections.

Additionally if you want multiple files or to not have to enter the file path every time you can specify a theme-changer config file with the --config flag or place it at ~/.config/theme-changer/config for auto detection.
The config is a list of files for theme-changer to auto affect unless the --path flag is set.
Example theme-changer config file:

	/home/username/.config/i3/config
	/home/username/.config/polybar/config.ini
	/home/username/.bashrc
	/etc/lightdm/web-greeter.toml

You can also set file specific variables not just declare sections:

	# @@commentString=//@@
This will comment and uncomment lines with "//" instead of the default "#".

While in my examples I do comment out the section declaration line this is not needed (It parses anything inside two sets of "@@") but if you don't comment out the lines then your config file might not be accepted by its program.

