/* 16:9 en match, 4:3 dans les menus, d'après les dessins par shader de l'image.
 * Mesuré : 170 à 700 en match ; plus de 100 est déjà le critère « match » des mesures.
 * shortcut: seuils non mesurés dans les menus, à ajuster si le journal montre des bascules en trop.
 * Test : cc -DVIEW_TEST -x c runtime/port/host_view.h -o /tmp/view && /tmp/view */
#ifndef HOST_VIEW_H
#define HOST_VIEW_H
#include <stdint.h>

/* *calm : images calmes d'affilée ; un fondu de moins de 15 images garde le 16:9. */
static inline int view_is_wide(int wide, uint32_t draws, uint32_t *calm) {
    if (draws > 100u || (wide && draws >= 40u)) { *calm = 0; return 1; }
    return wide && ++*calm < 15u;
}

#ifdef VIEW_TEST
#include <assert.h>
int main(void) {
    uint32_t calm = 0;
    assert(!view_is_wide(0, 60, &calm));                              /* joueur en 3D dans un menu */
    int w = view_is_wide(0, 171, &calm);
    assert(w && view_is_wide(w, 60, &calm));                          /* gros plan pendant le match */
    for (int i = 0; i < 14; i++) assert(w = view_is_wide(w, 0, &calm)); /* fondu */
    assert(view_is_wide(w, 171, &calm) && calm == 0);
    for (int i = 0; i < 15; i++) w = view_is_wide(w, 0, &calm);
    assert(!w && !view_is_wide(w, 60, &calm));                        /* retour au menu */
    return 0;
}
#endif
#endif
