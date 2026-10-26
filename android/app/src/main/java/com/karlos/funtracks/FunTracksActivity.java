package com.karlos.funtracks;

import org.libsdl.app.SDLActivity;

/**
 * Activité du jeu : celle de SDL3, avec SDL lié en statique dans libmain.so (le jeu), seule
 * bibliothèque à charger.
 */
public class FunTracksActivity extends SDLActivity {
    @Override
    protected String[] getLibraries() {
        return new String[] { "main" };
    }
}
