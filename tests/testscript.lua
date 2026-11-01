did_savestate = false

callback.onFrame(function ()

    if (movie.currentFrame() == 2 and not did_savestate) then
        runtime.saveState(1)
    end

    if (movie.currentFrame() == 4 and not did_savestate) then
        runtime.loadState(1)
        did_savestate = true
    end

end
)