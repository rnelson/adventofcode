# ADVENT~1

## Seriously? Why am I doing this to myself?

I've been going back and forth on a number of options for [Advent of Code 2026](https://adventofcode.com). The path of least resistance is to do it in C#, the language I use the most these days. I wouldn't mind derusting my Python skills and using that.

But I've always loved C++.

I also kind of want to do something _silly_. I considered a FreeBSD kernel module that solves the problems in kernel space. I considered doing a GUI app for Haiku, Windows 3.1, or even modern MFC.

Rather than use that newfangled C++23, I decided my silliness would be building it in one of the IDEs I used back when I was first learning C++.

I don't have an old PowerPC running OS X 10.3 that I can run an ancient Xcode on. But know what I _do_ have? x86 VMs running old things.

Specifically, I have a VM named `DEVBOX` that runs Windows 2000 Professional and has a bunch of old developer tools on it.

Back in high school, my mom bought a copy of the first release of [Turbo C++ Suite](https://en.wikipedia.org/wiki/Turbo_C%2B%2B#Borland_Turbo_C++_Suite) for me after the Computer Science department head recommended to her that I start learning C++. Coming from Visual Basic and Delphi, C++ was overwhelming since I was used to drag and drop rapid application development. I used the DOS and Windows IDEs to learn a little bit of C and C++, but didn't really start learning the language until college when my undergraduate program used it.

By that point, I had a fancy Windows XP desktop that I'd built and a PowerBook G4 with Xcode, so I was doing my work in Xcode and Dev-C++. Turbo C++ 4.5 was quite old by that point and already showing its age, so I never did much with it anywhere.

I tried to use it for this year's Advent of Code, but it doesn't want to write to the network share that my files live on. But Visual C++ 6.0 will!

As usual, I won't get anywhere near close with finishing this year's AoC, and doing my work in VC++6 with C++98 might make me quit much sooner than usual, but it's a fun challenge that entertains me.

Everything is built for Visual C++ 6 and the latest Intel C/C++ compiler, both using the C++98 standard. I run it on Windows 2000 and RHEL 10, respectively. It should also work well in a modern (or not so modern) GNU GCC `g++`.