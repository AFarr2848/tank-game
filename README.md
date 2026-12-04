# [Tank Game\!](http://afarr2848.github.io/tank-game)

#### Or “Tanks in the Dark” idc

---

## What is this?

This is a game that I made for my GAME 220 class. We were given a really open final project of “just make a game” so I made it hard for myself by setting out to write it from scratch.

The idea came from some Scratch tank game I remember playing in elementary school. It had the same maze and enemies in such, but also cool power-ups and multiplayer. I initially planned to implement both of those things in this game as well, but that would have been way more work and I’ve already put enough effort in lol. Maybe later?

The lighting is a really cool algorithm called [radiance cascades](https://radiance-cascades.com/) that I’ve kind of been looking for an excuse to use. I figured that fancy lighting in a maze would make for an interesting game, and I think the result is pretty fun\!  

If you find a cool bug (or have general suggestions / criticisms / compliments / life advice) pretty pls let me know :)


---

## Nerd Talk

This project uses a game engine written from scratch with C++ and OpenGL and compiles to JS via Emscripten. I’ve had a bit of experience writing graphics stuff, but I haven’t done anything serious with OpenGL. I like Vulkan better tbh but OpenGL has more support and I need it to run on whatever laptops my classmates are using. I think this is one of the last actual use-cases for OpenGL haha

I’d say the lighting is the main draw to this game and I think it looks nice (on a decent computer). It was definitely the biggest undertaking here between learning the algorithm, getting all the infrastructure set up to implement it, actually implementing it, debugging it for hours and hours, and finally desperately trying to improve performance. It had its moments of frustration but I think it was fun to do. It would have been miles easier if a proper GPU debugger existed for the browser, though. Fixing performance was the most annoying part because it consisted of tearing down everything to re-write it in a different, slightly faster way.

Speaking of performance: It’s not as good as I was hoping for. It runs great on my desktop, but that’s not a very high bar. I’m kind of worried that it will be unplayable for the general public’s laptops. Oh well, I tried.

Honestly, though, I’m pretty satisfied with the final state of the codebase. I like the different managers and such that I made and I don’t think it would be too hard to add more stuff to this in the future. I don’t feel the same way about my shaders; those are really really messy. I’ve been spoiled by bindless Vulkan.

Now for the elephant in the readme: AI. This project is not vibecoded. I wrote almost everything by hand (I don’t like cmake) and I understand every line of code. I used AI for debugging, finding performance improvements, general math help, and understanding OpenGL and radiance cascade details. I've (mostly) got nothing against AI development and vibecoding but the point of this is to learn. If i wanted to make this game the easy way I wouldn't have written my own engine from scratch lol

---

Every time I do a “big” project like this I can tell I learn a huge amount. Comparing the code I’m writing now to my earlier OpenGL and Vulkan tutorials is crazy. I can feel myself improving as I keep doing more stuff :). I’m sure I’ll look at this some day and think the same thing. At the end of the day, though, I don’t care about making some big professional-looking project. I’m just here to make pretty lights and learn to code. 

--- 

## Building

  1. Install [Emscripten](https://emscripten.org/docs/getting_started/downloads.html) and cmake
    - Make sure `$EMSDK` is set or `/etc/profile.d/emscripten.sh` exists

  2. Run `build.sh`

  3. Run `emrun dist/index.html`

