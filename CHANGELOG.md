## [Unreleased]
### Added

* Can tweak the number of cpu cores seen by the game
* Vulkan: Use a fence to wait for each image to be presented (#741)
* Add a command-line option to set any setting at startup
* Add an option to set any environment variable on the game process
* Add Unity VideoPlayback hooks
* Add a settings to wait for unity video preparation before playing
* Add hooks to prevent custom savefile stream buffering
* Add hook to SDL_CreateWindowWithProperties()
* Implement SDL_OpenAudioDeviceStream()
* Add hooks for Unity 2023
* Hook another physX function to prevent a softlock
* Steam: add flat api hooks
* Add denominator for custom framerate encoding
* Use swscale to resize encode video and prevent video
  split on resolution change
* aarch64: add the clone wrappers
* aarch64: implement TLS save/restore
* aarch64: disable AVX2 signature search
* Add input events for SDL3
* Propagate xlib events to parent when not interested
* Add SDL3 SDL_Un/LockAudioStream hooks
* Implement XSetInputFocus()
* lua function to trigger the game shutdown
* Register threads whose creation was not intercepted
* Add quiet mode
* Add unit tests

### Changed

* Include all SDL2 needed definitions
* Try to support games calling vk functions directly
* When both SDL2 and SDL3 functions exist with same name
  and different arguments, implement a trampoline function
  that can forward arguments to the right function
* Vulkan: switch to immediate present mode if available
* Buffer writes to savestate page flag file
* Disable asynchronous processing in FMOD Studio
* Xevent async options only wait for events pushed during the
  last frame, not all events
* Use common top-window to detect when game window has focus
* Use real structs for SDL_GameController and SDL_Joystick (#766)

### Fixed

* Skip freeing cursors that were not loaded
* Fix sound mixing for uncontrolled time
* Fix concurrent access to action queue causing a crash in libTAS
* Vulkan functions loaded through dlsym are correctly hooked
* Protect pthread keys access
* Always set savefile streams as read/write
* Add SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK and SDL_AUDIO_DEVICE_DEFAULT_RECORDING
  values for SDL_GetAudioDeviceFormat()
* Fix savestate crash on new kernels (fix #745)
* Remove RTLD_DEEPBIND flag in dlopen to fix symbol preloading
* Fix audio encoding not providing samples when no mixing
* Don't assume a 4K page size
* Fix SDL_RenderSetLogicalSize being called with 0s
* Set the mode for Xlib focus events (#156)
* Feed the game window to ImGui on every frame, as it may have changed
* Let ImGui manage the DescriptorPool creation, fixing a type error
* Cleanly exit libTAS in non-interactive mode
* Detect and handle cloning when CAP_CHECKPOINT_RESTORE is not set

## [1.4.8] - 2026-05-14
### Added

* Debug window for file descriptors
* File Debug OSD shows all files with types
* Hook SDL_SetWindowResizable to avoid a window resize call (fix #700)
* Input editor: highlight failed edit in red (#705)
* Improve realtime playback target fps
* Input editor: Add a "+" column

### Changed

* Don't enforce memory commit of a 8MB stack, but support stack changing size
  between savestates (#684)

### Fixed

* Savestates now restore better file descriptors
* Fix SDL getting window dimensions of zero
* Better handling of opendir/readdir and savefiles
* Fix the Unity job handling not calling the completed callback
* Fix crash when using lua input function outside onInput callback (fix #697)
* Fix a crash when pasting no input in the input editor (fix #696)
* Fix lua script getting activated when modified (fix #692)
* gui.pixel() now actually draws a pixel (fix #691)
* Fix encoding softlock when resolution has changed (fix #689)
* Fix Paths settings not saved
* Fix a crash when fastforwarding under Vulkan
* Fix desync in GM:S startup due to missing event mask (#695)

## [1.4.7] - 2025-10-06
### Added

* Add input events in movies
* Offer undo/redo in input editor
* Highlight undo/redo operations
* Audio gain setting
* Add alignment to ram search
* Add begin/end addresses in ram search
* Add byte array type in ram search
* Add minimal hooks for xkbcommon to fix ruffle keyboard layout
* Add a window to modify movie settings
* Add more extra rows in input editor
* Add hex viewer
* Open and seek hex viewer from ram watch
* Show converted values from hex view selection
* Implement `XRRGetCrtcTransform()`
* Use Mesa's lavapipe when "force software rendering" is checked
* Extend the rewind to all input operations
* Add stacktrace to logging and coloured log levels
* Jsdev protocol can send jostick hat inputs as buttons
* Option to multiple an entire input column by a factor
* Add hashes in savestates for debugging
* Map savefiles in memory so that they are saved in states
* Ram Watch can use pointers to the stack
* Attempt to set tid of recovered threads using clone3
* Track opened files that were deleted so we can map them in state loading
* Add versions for SteamUser API
* Add dummy hooks for pulseaudio
* Add versions for SteamUserStats API
* Add the setcap command in hook so that it is called on make install
* Add support to .AppImage games
* Ram watches can be frozen
* Ram watch/search can handle string type
* In Ram watch window, values and labels can be edited directly
* Add paths to Settings
* Highlight changes in the hex view
* Ram Search: highlight results that would be removed by future search
* Add `strace` to the list of debugger programs
* Add a menu entry for saving/loading states
* Cleanly restore file descriptors after loading a savestate
* Ram watches can be reordered
* Analog inputs can be added to input editor
* Lua file automated reload supports editors that replace the file
* Try supporting swr_alloc_set_opts2 even when compiled with old library
* Enforce mesa software rendering even when nvidia driver is loaded
* Catch when ffmpeg process exited
* Add more hooks to prevent mouse capture
* Implement fake window coords instead of (0,0)

### Changed

* Change ram search field from double to string that is then parsed
* Use monospace font for ramwatch/search addresses and values
* Allow setting a video encode framerate even without variable fps
* Remove variable framerate setting
* Raise threshold in deterministic timer to obtain constant running fps
* Use tristate checkboxes for debug print categories
* Remove recording of the mouse wheel value. It must now be set through the
  input editor only

### Fixed

* Games may try different OpenGL function loaders, so reload again all functions 
  everytime
* Use GL_BACK_LEFT for glGetFramebufferAttachmentParameteriv in OpenGL
* Fix inode parsing when reading game memory layout
* Fix seeking to stream after savestating
* Add a steam callback for async filewrite
* Fix input editor crash when no movie loaded
* dlopen() supports passing a savefile
* Fix state loading ignoring the first memory segment
* Fix check in file being mmaped during state loading
* Bugfix where marker would not appear on panel if last one
* Fix autohold not applying consistently
* Fix removing multiple ram watches
* After a savefile is renamed, flag the old savefile as removed
* Support writes past the end of custom SaveFile streams
* Only edit input editor analog values after double-click
* Fix Vulkan bug where vkCreateInstance would not be hooked
* Avoid duplicate pthread ids
* Fix and update hook patch method

## [1.4.6] - 2024-07-05
### Added

* Screenshot
* Add double-click on Ram Watch window to edit watches
* Highlight hovered column in the input editor
* Add Shift modifier for text input
* Handle softlock inside snd_pcm_wait()
* Set corresponding radio button when changing a screen resolution value
* Save and intersect pointermaps
* Check for more Steam interface versions
* [ImGui] Show redraw fps on main menu
* [ImGui] Idling when no activity
* [ImGui] New audio debug window
* [ImGui] Show game inside a window (OpenGL)
* [ImGui] Show game inside a window (Vulkan)
* Add lua memory.baseAddress() function (#561)
* Autodetect game engine and enforce some settings
* [ImGui] When detached, game window can be resized
* Disable a dotnet speed check (#590)
* Hook getrandom()
* Implement mouse wheel input
* RMB + wheel does advance and rewind frames (#594)
* Add a Markers table in input editor
* Hook AkAudio to enforce ALSA
* Add ALSA asynchronous playback
* Program can download and load some common missing libraries to run games
* Remove multiple markers (#596)
* Add more lua functions (savestates, ff)
* Implement ppoll
* Implement snd_async_handler_get_callback_private
* Allow users to resize analog columns in input editor
* Add more options to lua gui.text
* Add lua memory.readcstring()
* Add lua quad draw
* Sync newer Unity engine games that are bundled with symbols
* Support game window detach on SDL2 renderer
* Show number of selected frames in input editor
* Clip lua shapes inside game window
* Show a progress bar when seeking
* Add lua window
* Implement SDL grab functions
* Add ImPlot and Unity job count debug window
* Prevent games from knowing that game window is hidden or minimized
* More checks and display errors on Ram Search
* Add SteamInternal_SteamAPI_Init implementation
* Option to hide markers view (#603)
* Optimize the movie prefix check by using information from the state list
* Implement autohold and autofire on input editor
* Debugger can be attached during game execution
* Prevent games from using Wayland
* Allow attaching debugger for systems having restricted ptrace
* Add log level
* Add hooks for the new stat/lstat/fstat aliases (#611)
* Add checkboxes to enable/disable all log categories

### Changed

* When input editor is opened, always load savestates in playback mode
* Speedup movie loading and input pasting by not using regex
* Framerate display more clear in input editor
* Switch OSD to Dear ImGui
* Default monotonic time to 1s to prevent weird behaviours on some Unity games
* Improve the way to detect the location of SDL_DYNAPI_entry address
* Improve "Skip unmapped pages" by detecting uncommitted segments
* Cleaner state saving code and compress with stream instead of packets
* Queue saving memory pages for less write() calls
* Queue saving compressed memory pages to be saved in temporary memory segment
* Change ImGui font to Roboto Medium
* Change streching in some fields of main window (#599)
* Accept floats for lua draw commands
* Don't sleep on main thread when fast-forwarding
* Don't execute lua onPaint callbacks when non rendering to improve fast-forward
* We can duplicate multiple selected rows, and improve insertion/deletion
* Remove backtrack savestate and invalidation
* Pick a better state to rewind to
* Better handling of infinite poll with ALSA
* Update BalloonTip class from Dolphin
* Make menu bar transparent
* Lua can now modify movie inputs even in playback mode
* Use a splitter between input editor and marker panel
* Expand last column of Marker panel

### Fixed

* Disable backtrack savestate when encoding
* Fix hookpatching a function that starts with CALL instruction
* Update hookpatch method
* Fix no-recording backup movie not stored in savestates
* [ImGui] Force redraw before state saving/loading
* Support glViewport() for OpenGL resizing
* Support rebuilding swapchain after window resize (#558)
* Get all Vulkan function addresses in advance, so that we don't rely on the
  game getting those 
* Use our own Vulkan descriptor pool to control the descriptor set count
* Add correct Vulkan pixel size, and fill fourCC values for encoding
* Add hidden version argument to FMOD_System_Create (#560)
* Protect adding logs to ImGui
* Prevent ImGui log during savestates, because it could allocate memory
* Guess ImGui input window size so that it is not truncated during encode
* Tab key now work as hotkey when input editor has focus
* Fix pointer scan for 32-bit games
* Fix audio mixing with non-integer samples per frame (#600)
* Inserting a marker does update correctly the marker table
* Add sanity check when no buffer size is provided in SDL_OpenAudio()
* Ruffle OpenGL ES GUI fixed by ImGui update (#604)
* Fix ImGui X11 to append selected events instead of replacing them
* Scale lua draws when game window is detached
* Scale pointer coordinates when game window is detached
* Fix some savestate crashes by allocating memory on each thread stack before
  suspending, so that the mutex lock call always happens at the same place in
  stack
* Fix snd_pcm_wait() softlock having incorrect comparison operators
* Prevent games from seeing window resizing to fix game window detach
* Update thread stack address when part is maked as non-rw
* Fix game window detach when "OSD on video encode" is checked

## [1.4.5] - 2023-10-22
### Added

* Add a "Save as default" button for the Encode window (#507)
* Revamp settings
* Draw a crosshair on current pointer coordinates (#510)
* Add a timeout for waiting on Unity threads (#515)
* Add new SDL audio functions and update SDL_dynapi (#518)
* RAM search can be interrupted
* Hook mono sleep function
* Implement XIQueryDevice()
* Implement SDL_JoystickGetDeviceInstanceID()
* Add a window for lua output
* Manage lua scripts and change the callback system
* Add a performance timer for monitoring
* Implement FocusIn/FocusOut inputs (#367)
* Add lua window to manage scripts (#519)
* Update the seek frame during rewind (#530)
* Update to newer libswresample library
* Reload lua scripts when modified by user (#519)
* Debug errors show file and line
* Add markers to frames in input editor (#548)
* Add an option to pause on markers
* Save a backup movie when user did not set a recording movie

### Changed

* Remove code needing c++17, and add the c++11 compile flag (#516)
* Don't skip frames in Vulkan for now (#492)
* Immediately detach all created threads, and handle joinable state manually
* Settings has its own menu and opens the corresponding tab (#521)
* Merge controller added/removed into single flag
* Don't use O_TMPFILE for memory map file, as it may not be available (#524)
* Check and update movie length during last frame instead of one frame later
  and mark it as modified
* Enforce No Sleep on Unity games
* Use a different lua state for each script
* Set settings window as main window (#567)

### Fixed

* Fix OSD SDL2 renderer memory leak
* Fix SDL_GameController functions as they raised the maximum number of buttons
* Get game window size from SDL2 when possible (#513)
* Set pixel buffer and pack row before reading pixels (#505)
* Suspend sigaction for our checkpoint signals
* Handle unusual and long memory section filenames
* Disable scroll freeze when pausing during rewind (#528)
* Fix scrolling to current frame not working when input editor was scrolled to bottom
* Fix fopen savefiles that couldn't be read (#547)
* Use correct prototype for SDL1 SDL_CreateThread()
* Fix input editor variable framerate values not showing off correctly
* Save GL unpack alignment for OSD
* Synchronize movie input access
* Fix lua stack when scipt has error
* Fix lua stack when calling a callback
* Prevent triggering a setting save when loading settings (fix #582)

## [1.4.4] - 2022-10-25
### Added

* Split deterministic timer into monotonic/realtime (#474)
* Users can change realtime (#474)
* Users can set the initial monotonic time (#480)
* New commandline option to run a lua script
* Split insert into insert blank frame and duplicate
* Add SDL_GameControllerType functions
* Add the possibility to specify custom monitor resolutions
* Add a debug native fileio option
* Skip GL draw function for EGL
* Add an option to disable fastforward during input editor rewind (#491)
* Add an option to keep rendering during fastforward (491)
* Alert when an input column cannot be removed
* Add more SDL joystick function hooks for recent FNA builds
* Add a setting to skip all sleep calls

### Changed
### Fixed

* Noop XcursorLibraryLoadCursor to fix a Ruffle crash
* Support SDL Audio Queue underrun (#484)
* Avoid using uninitialized `value_type_size` in ram search (#488)
* Fix Vulkan encoding for odd window resolutions
* Protect for spaces when searching game libraries (#496)
* Store thread state in savestates, and check for state match when loading (#503)
* Fix hitting "New" in RAM search not doing anything the first time
* Prevent using "Search" before "New" in RAM search (#504)

## [1.4.3] - 2022-03-27
### Added

* Implement SteamInternal_FindOrCreateUserInterface()
* Add shaders for OpenGL ES (#441)
* Add history for game command-line arguments
* Support binding keys to mouse buttons
* Add a toggle fast-forward hotkey
* Implements alGetString() (#447)
* snd_pcm_recover() now supports underrun
* Add interface to SteamClient, and add v020
* Add another method to find dlfct symbols (#435)
* Add Unity sync values for Dandara
* Show pending input changes in the input editor when rewinding.
* Ram Search window can be cleared
* Add SDL_GetTicks64() (#461)
* Implements snd_pcm_hw_params_get_rate()
* Implements glXMakeContextCurrent()
* Add a warning for possible time-tracking option
* Don't wait for initial socket connection when game has stopped
* Complete lua input category
* Simple autodetect of game libraries
* eglGetProcAddress() is also used for gl functions
* Prevent a mono sleep from adding variable time to the timer
* Reorder codecs and add Ut (#467)
* Better implementation of pointer grabbing and mask

### Changed

* Raise the minimum audio buffer size
* Change default video codec to x264rgb
* Rework the ram search entirely (#268)
* Parsing /proc/self/maps no longer requires loading the entire file in memory
* Write a proper PRNG to fill /dev/urandom (#474)
* Input editor: insert a copy of selected frame instead of blank frame

### Fixed

* Fix variable RNG seed in Papers Please (#422)
* Fix some keys with modifiers that are mapped to keys from another layout
* Fix ALSA underrun support (fix #426)
* Fix SDL2 hooking when different library name
* Update SDL_GetKeyboardState returned value (#440)
* Fix writing back savefiles on restart (#433)
* Check for invalid SDL audio device (fix #432)
* Remove unused LIBTAS_HAS_XINPUT which broke XInput opcode (fix #430)
* Don't handle xcb events when 1x1 windows are created (#441)
* Fix flags when restoring a file mapping (#445)
* Fix some GL OSD black rectangle (#444)
* Input editor toggling is now synced with main thread, preventing rare cases
  of concurrent changes in the movie
* Dragging in the input editor now toggle all inputs in between
* Change audio context locking
* Fix bug when accessing samples of empty buffer
* Fix bug when accessing past the audio buffer (#463)
* Disable xevent filtering used for composition (#443)
* Support internal glibc TLS functions not available anymore
* Ignore SDL_SetWindowSize() when fullscreen
* Invalidate OSD texture if SDL2 renderer changed (#473)

## [1.4.2] - 2021-07-06
### Added

* Add the execution permission if possible
* Show a specific message when user specify a script as game executable
* Add lua scripting
* Check for gdb presence
* Use vdpau-va-gl for vdpau software rendering (#390)
* Implement multiple SDL audio devices
* Clicking the first column seeks to frame in input editor
* Lua memory read and write float/double
* Basic MacOS support
* Input editor: option to disable autoscroll (#182)
* Input editor: option to seeks to current frame after rewind (#134)
* Input editor: show state invalidation as gray area when threads changed
* Add setting to not load movie metadata
* Input editor: pasting while selecting a range repeats the paste frames in range
* Allow games to use the native Steam API
* Implement SDL_GetWindowFromID() (#409)
* Implement more X*LookupString() functions
* Check for socket file removal errors
* Input editor: Prevent users from setting blank input labels
* Ram Watch: Add intermediate addresses for pointer chain
* Lua: add line and ellipse drawing
* Advance time for .NET speed checks (#303)

### Changed

* Remove "save screen" option (always on)
* Change again the threshold for triggering a non-draw frame
* Don't scroll input editor when rewinding (#381)
* Raise the limit of thread number in states
* State loading doesn't write zeros on zero pages, preventing allocations
* Switch input mapping to tabs
* Optimize UI refresh with timer
* Switch OpenGL OSD using shaders. Adds transparency.

### Fixed

* Exit the game if the socket connection is lost
* Fix ram watch offset parsing
* Disable Start and attach gdb for wine games
* Fix SDL_Lock/UnlockAudio that can be called multiple times (#385)
* Remove keyboard_support setting (#386)
* Correctly handle opening of /dev/input/event|jsdev with writing flag
* Fix pitch for OpenAL
* Fix some labels in the input editor being truncated
* Set timezone to UTC+0
* Send low-level window closing event even if game uses SDL (#395)
* snd_pcm_writei() should block until all frames can be played
* Fix controller inputs when controller window has focus
* Add modifier to SDL key event (#405)
* Handle savestates from previous execution that were performed after game 
  exiting (because forked savestate) (#407)
* Fix and improve SDL2_renderer HUD (#410)
* Fix "OSD on encodes" being broken
* Fix the method to detect the game's `SDL_DYNAPI_entry` symbol
* Input editor: Allow modifiers when adding a new column
* Ram Watch: Fix the definition of base address of file

## [1.4.1] - 2021-01-02
### Added

* Savestates can be compressed
* Middle button to reset controller axis to 0
* Hook getpid() used for prng seeding
* Option to use a forked process to save state
* Accept hotkeys when input editor and controller inputs window have focus (#349)
* Store input column order from input editor in movies (#328)
* Implement SDL_Lock/UnlockAudio (#358)
* Implement ram watch saving/loading
* Pointer scanning can start from any file-mapped memory
* Prevent SDL from creating custom cursors
* Non-blocking ALSA mode (#361)
* Add a non-interactive mode
* Support window title change from XChangeProperty()
* Add VDPAU rendering
* Add missing fields in Xlib input events (#365)
* Add special case for dlsym(RTLD_NEXT) (#82)
* Remove input events from window event masks (#365)
* Add basic EGL support
* Add commit version and date to window title
* Add cubeb support
* Implement ALSA underrun (#371)
* Implement Steam callback mechanism
* Implement Steam Networking
* Implement more of Steam remote storage
* Implement dirent API
* Check for shared config size between program and library
* Closing the game window takes effect even when paused (#65)
* Can remove multiple ram watches
* Implement greenzone using existing savestates (#134)
* Add an option to allow games to warp the mouse pointer (#378)
* Add nondraw frames in input editor
* Add Different By in Ram Search

### Changed

* Add timeout to timer when main thread polls and timeout
* Update input editor before game is launched (#340)
* Handle game closing a bit more cleanly
* Don't save movie savestates on disk until game exit

### Fixed

* Filter SDL1 active events (#351)
* Handle interrupts in socket messages (#342)
* Fix calls to XFreeEventData() when not GenericEvent (#361)
* Support partial ALSA audio buffer writing (#361)
* Stop screen capture on GL context destroy (#370)
* Don't set SDL_DYNAMIC_API for wine games
* Open natively a special file by jemalloc to avoid deadlock
* Check native events when XCheck*Event() returns nothing
* Free ScreenCapture when glx context is destroyed
* Prevent recursive calls to dlsym (#369)
* Fix getting monitor resolution for fake fullscreen
* Save clock_id per conditional variable
* sem_timedwait converts timeout relative to real time
* Forked processes are set to native
* Support spaces in commandline argument (#333)
* Handle when no font was found (#376)
* Fix init audio source volume and pitch when created
* When unavailable swresample, disable mixing instead of crashing
* Input editor: Support copy/delete any selection of rows

## [1.4.0] - 2020-06-19
### Added

* Add async SDL events handling (#166)
* Implement relative mouse inputs
* Add a setting to warp the pointer to the center of the screen after each frame
* Implement SteamHTTP and SteamGameCoordinator
* Users can use Proton instead of wine for launching Windows games
* Catch memory shortage in RAM Search
* Implement more behaviors of pointer grabbing
* Option to disable audio completely (some games don't accept that and quit)
* Hook LdrGetProcedureAddress() by patching ntdll.dll.so
* Add a full wait setting
* Add thread synchronization methods
* Introduce game-specific settings
* Input Editor colors are adapted from the chosen Qt5 theme (#308)
* Toggle every other input in editor with Ctrl+Click
* Fill SDL event windowId field
* Add a minimum value for input editor column width, because the default value
  is too high on some systems (#316)
* Add a Dockerfile and instructions to build the container
* Add sync setting for Hollow Knight
* Add epoll_wait hook (#321)
* Add snd_pcm_pause hook (#321)
* Add a converter from .hltas inputs
* Offer all common keys in the input mapping, even the ones not mapped in the
  user's keyboard layout
* We can add raw keyboard inputs to input editor (#326)
* Implement ALSA poll mechanism (#321)
* Grow the stack to its maximum at startup, to avoid unintialized stack growth (#337)
* Add variable framerate setting (#22)
* Encode at fixed framerate when variable framerate (#22)
* Check movie length at the end of playback

### Changed

* Monitor refresh rate now matches the framerate setting in libTAS
* Simplify the OpenGL performance setting
* Add horizontal scrollbar in the input editor (#316)
* Change the format of the input file, to make it more robust and adaptative (#332)
* Input Editor window can get behind main window (#334, #49)
* Home/End keys in the input editor move to top/bottom row (#335)
* Use periodic UI update for performance

### Fixed

* Don't use libavutil functions when configuring swresample context (#106)
* Fix a crash when seeking an audio source without attached buffers
* Memset unmapped memory when loading a savestate (#291)
* Don't link swr_free on AudioSource destructor (#294)
* Rearrange movie/config settings and their update on UI (#296)
* Fix restart toggle on input editor (#292)
* SDL Text Input is activated by default
* Fix input/hotkey mapping from config file (#302)
* Check mask size in XISelectEvents
* XI_RawMotion now uses raw inputs
* Track handles of savefiles
* Fill asynchronously fake /dev/urandom for games that read a large number of bytes (#310)
* Check for multiple opened pcm, and only keep the last opened
* Support multiple ALSA connections
* SDL relative mouse movement should ignore window clipping
* Add relative paths to savefiles
* Protect concurrent access to SaveFileList
* Support SDL_GameController* calls with null handle
* Set current cell when removing a row in input editor so that array keys work (#329)
* Fix locale names (#267)
* Fix when savefile was removed and re-opened (#267)
* Clear the event queue between game executions (#325)

## [1.3.5] - 2019-11-26
### Added

* Both 32-bit and 64-bit libtas.so libraries can be installed, and the program
  will select the correct one depending on the game arch
* Hook Xinerama for games gathering the monitor resolution
* Detect Windows executable and transparently call wine on it
* Add a loadbranch hotkey to load the entire savestate movie in playback mode
* Prevent the game screen from appearing unresponsive when the game is paused
* Don't scroll input editor after manual scrolling, until current frame is not visible
* Prevent monitor resolution change
* Add border/title on fullscreen window
* Check that GUI and library git commit match
* Controller connect/disconnect inputs
* Save Steam Remote Storage files to a game-specific directory
* Implement non-callback SDL Audio
* Implement SDL_GameControllerRumble and SDL_JoystickRumble
* Implement custom /dev/urandom and /dev/random Unity's UnityEngine.Random
* Implement custom /proc/uptime used by Unity's System.Random
* Prevent game window from staying on top
* XCB windows hooks
* XCB events hooks and keyboard/mouse events
* XCB pointer hooks
* Add a "No Wait" setting
* Add a xevent synchronization at frame end
* Support for multiple Steam class interfaces
* Implement OpenAL ALC_ALL_ATTRIBUTES parameter

### Changed

* Don't require /proc/self/pagemap to exist for savestating
* Switch to autotools
* More optimized Ram Search
* Synchronize xevents when a pop() didn't return an event, instead of when
  the event queue is empty (for cases when poped with event mask)
* Old LD_PRELOAD content is preserved

### Fixed

* Don't assume heap segments have the same protection
* Handle when state saving failed
* Fix insert frame not working after delete frame
* Better ALSA implementation
* Don't require specific swresample or avutil version
* Recursively create parent directories when creating a directory
* Sanitize SDL Audio specs
* Restore the game screen everytime, to avoid dirty buffers to be drawn

## [1.3.4] - 2019-04-08
### Added

* Add an extra row in the input editor to add frames and copy at the end
* Use appveyor for automated building
* Add support for SDL_UpdateWindowSurface() screen update
* Hook udev to populate joystick information
* Block access to pulseaudio, so that games fallback on alsa
* Drag analog inputs in the input editor
* Implement XI2 inputs
* Add some tooltips
* Handle wait timeouts
* Add an option to enforce determinism when events are pulled asynchronously
* Show recording/playback toggle in the OSD messages
* Store custom input names from the input editor in movies
* A thread creating a window is considered as the main thread
* Add shortcuts to some input editor options

### Changed

* Implement evdev/jsdev with pipes
* Remove time tracking all threads from movies/config
* Only offer to load a previous savestate movie if it's possible
* Remove the main thread condition in nondeterministic timer

### Fixed

* Fix SDL_BlitSurface hooking
* Fix a race condition on file handle list
* Fix evdev/jsdev hat inputs
* Enforce a minimum column size for analog inputs in the input editor
* Resize columns when it is needed
* Prevent zombie game processes

## [1.3.3] - 2019-02-08
### Added

* Implement more Xlib keyboard mapping functions
* When loading a savestate of previous game iteration, the movie is loaded
* Improve the support of virtual screen resolution for non-SDL games
* Prevent Xlib games to switch to fullscreen
* Implement an auto-restart feature
* Manually add audio latency for better playback
* Add a restart input
* Add an option to make a savestate each time the thread set has changed
* Lock inputs in the input editor

### Changed

* Take advantage of SDL2 dynamic linking mechanism for better SDL2 hooking
* Store files in $XDG_DATA_HOME and $XDG_CONFIG_HOME (usually ~/.local/share and ~/.config)

### Fixed

* Fix zeroing pages when incremental savestates feature is disabled
* Specifying a movie in commandline does not truncate the file anymore
* Fix a crash when renaming the frame column in input editor
* Fix behavior when SDL_JoystickOpen is called multiple times
* Print the correct char for common keys when typing text (non-SDL)
* Restore file offsets and close files when loading a savestate
* Fix a freeze in the input editor
* Fix a typo in SDL text input
* Make savefiles streams unbuffered to avoid data loss

## [1.3.2] - 2018-11-16
### Added

* Add locale setting
* Store md5 hash of game executable in movies
* Option to enable/disable dummy Steam client
* Implement OpenAL loop points
* Hook Xlib window resize
* Support for SDL1 rendering using surface blitting
* Mouse position recalibration to match game cursor position
* Add savestate slot to input editor
* Old autosaves are removed
* Autosave configuration window
* Desktop entry file
* ALSA mmap writing

### Changed

* Use system command for compressing/decompressing instead of tar/zlib libraries
* Implement more of the Steam API
* Register removed files as savefiles
* Rename program linTAS into libTAS

### Fixed

* Initialize audio sources that are reused
* Fix controller sliders
* Fix unsigned ints showed as signed in RAM Search
* Recreate texture/fbo when a new GL context is created
* Fix SDL1 keyboard layout
* Wait for threads to register
* Detect auto-repeat cases when detectable auto-repeat is not supported by the server
* Fix crash when loading a savestate on a non-draw frame
* End screen capture when SDL renderer is destroyed
* Register all connections to X server (for savestates) instead of just one
* Fix screen capture of SDL1 surface
* Autosave and exit save when movie is modified in the input editor
* Increment rerecord count if the movie was modified in the input editor

## [1.3.1] - 2018-08-30
### Added
- Xlib cursor and pointer warping functions
- Force FMOD to output to ALSA, and removed PulseAudio hooks
- Kill button to terminate a hanging game process
- Hook SDL text input
- Copy/cut/paste options in the input editor
- Start implementing Steam API to support some Steam games
- Support pthread keys for recycled threads, add add an option to disable thread recycling
- Movies can store annotations

### Changed
- Remove all ffmpeg API, and use a pipe to send video/audio using nut muxer

### Fixed
- Fix OpenAL deadlocks
- Change frame sleep logic to get fps closer to target fps
- Auto-repeat bug, which forced to disable xlib auto-repeat during the game execution
- Encode the first frame when starting encode before the game is launched
- Encode non-draw frames at game startup as blank frames
- Add encode segment number in encode filename
- Memory region permission is set when loading a savestate
- Fix some pointers overflow on 32-bit arch
- Audio buffers are cleared before calling the callback (SDL1 Audio)

## [1.3.0] - 2018-07-30
### Added
- Analog inputs in input editor, which are also editable
- Incremental savestates
- Store savestates in disk or RAM
- Simulates a system with english language
- Display ram watches on game screen
- Add pointers to ram watches
- Add a pointer scanning window to search for chains of indirection to a specific address
- Values can be poked into a game address
- Fast-forward skip modes
- Insert frames and truncate inputs in input editor

### Changed
- Some default fonts are chosen in priority for OSD
- Better savefile handling

### Fixed
- Set the repeat attribute in SDL2 key events, fixing keyboard inputs in SWD2
- Support thread exit with recycled threads
- Fix frame boundary trigger when game sleeps at startup, may affect sync

## [1.2.0] - 2018-05-28
### Added
- Input editor
- Recording mode when input editor is opened does not truncate the movie
- Recycle threads so that savestates always see the same number of threads
- OSD element can be positioned by the user
- Add messages on the OSD
- Add a status bar on the main GUI window

### Changed
- Offer fractional instead of integer framerate. This allows games like VVVVVV which uses 34ms frame interval to run at the exact speed without additional non-draw frames
- The whole movie is stored when savestating, not just the movie until the current frame. This way, users don't loose future inputs when using recording mode with input editor opened

### Fixed
- Don't add an extra frame when user stops the game
- Remove a memory leak caused by allocated keycode-keysym mapping
- Fix garbage inputs caused by uninitialized inputs when game does not have focus
- Always simulate the game window being on top-left corner so that games using global mouse coords do not desync
- Savestates work with audio not muted
- Change the way of hooking dlfoo functions because it broke on glibc 2.27 (now using `_dl_sym` to get the real dlsym)
- Fix the time increase at frame boundary when the game had some sleep calls, so that the time remains a multiple of the framerate increment
- Fix games using SDL mixer by replacing calls to `SDL_MixAudio` by `SDL_MixAudioFormat`, the former needed an audio device opened
- Always make logical and screen coords match on SDL2

## [1.1.1] - 2018-03-25
### Added
- Simulate a specific monitor resolution.
- Improve fastforward by skipping OpenGL draw functions.
- Initialize allocated memory with zeros, fixing desyncs in some games.
- Add author field in movie files.
- Add an option to pause at a specific frame.

### Changed
- Don't rely on the keyboard layout to determine keycodes from keysyms when feeding inputs to the game. Now using a standard qwerty keyboard layout.
- Changed the way to store the game screen when using OpenGL (using framebuffers and renderbuffers). Now the screen capture stays inside the GPU, except when doing an encode.

### Fixed
- Always display the last frame of a movie during a fast-forward, so that a TAS can be more easily resumed.
- Movie file browser does not ask for overwrite confirmation anymore.
- Add an extra movie frame corresponding to the game startup, so that frame count and system time now match. Old movies will desync, the user needs to add one blank frame at the beginning.
- Using both frame-advance and fast-forward now produces a faster frame-advance running speed.

## [1.1.0] - 2018-02-25
### Added
- Add full controller inputs, including analog inputs.

### Changed
- Switch from FLTK to Qt.
- Change the config file format and movie file format to use QSettings instead
of Fl_Preferences.

### Fixed
- Use stack_t type to fix a compile error on recent glibc.
- Fix a freeze when loading a savestate after a thread has been destroyed and
immediately created, in which case pthread library recycle the same id. Now
the state cannot be loaded in this case.
- Releasing the frame advance key with another key now correctly stops the
frame advance auto-repeat feature.

## [1.0.0] - 2018-02-09

Initial release.
