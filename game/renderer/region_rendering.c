/**
 * @file region_rendering.c
 * @brief Fond des menus : chargement de MenuBkg.dat, liste des régions à dessiner et leur dessin
 * (0x00401000-0x0040183B, premier fichier de l'exécutable).
 *
 * Les données de ce fichier ne servent qu'à lui. 0x004011C0 et 0x00401730 suivent le
 * déroulement de l'original.
 */

#include <stdio.h>
#include "platform/ft_fs.h"
#include <stdlib.h>
#include <string.h>

#include "game/base_types.h"
#include "game/renderer/region_rendering.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"
#include "render/ft_render_texture_pack.h"

/* Contenu de MenuBkg.dat, chargé d'un bloc : quatre coins de 16 × 19 pixels, 27 bords gauches et
 * 31 bords droits de 32 × 19 pixels (un par décalage horizontal vers une région voisine), quatre
 * blocs lointains ou de recouvrement de 16 × 19 pixels, et les 24 couleurs du corps d'une région. */
typedef struct FtMenuBackgroundFile {
    unsigned char top_left[304];
    unsigned char top_right[304];
    unsigned char bottom_left[304];
    unsigned char bottom_right[304];
    unsigned char left_edges[27][608];
    unsigned char right_edges[31][608];
    unsigned char left_far[304];
    unsigned char right_far[304];
    unsigned char left_overlap[304];
    unsigned char right_overlap[304];
    unsigned char fill_values[24];
} FtMenuBackgroundFile;

typedef struct FtRegionNode {
    int left;
    int right;
    int row;
    int vertical_offset;
    int remap_mode;
    struct FtRegionNode *next;
} FtRegionNode;

static void ft_gfx_release_region_node_chain(FtRegionNode *node);
static void ft_gfx_render_region_node_with_neighbor_masks(FtRegionNode *node);
static void ft_gfx_fill_region_span_with_byte(
    unsigned char *destination,
    int count,
    unsigned char value);
static void ft_gfx_blit_vertically_flipped_masked_region_block(
    const unsigned char *source,
    int source_row_stride,
    int source_row_count,
    unsigned char *destination,
    int destination_row_stride);

/* Décalages en octets des blocs de MenuBkg.dat (voir FtMenuBackgroundFile) : bords gauches à
 * left_edges[0], bords gauches décalés à left_edges[13], bords droits à right_edges[0] et bords
 * droits décalés à right_edges[15]. */
enum FtRegionMenuBackgroundLayout {
    FT_REGION_ROW_HEIGHT = 19,
    FT_REGION_FILL_ROWS = 24,
    FT_MENU_FILL_VALUES_OFFSET = 37696,
    FT_MENU_LEFT_NEAR_OFFSET = 1216,
    FT_MENU_LEFT_SHIFTED_OFFSET = 9120,
    FT_MENU_LEFT_FAR_OFFSET = 36480,
    FT_MENU_RIGHT_NEAR_OFFSET = 17632,
    FT_MENU_RIGHT_SHIFTED_OFFSET = 26752,
    FT_MENU_RIGHT_FAR_OFFSET = 36784,
    FT_MENU_LEFT_OVERLAP_OFFSET = 37088,
    FT_MENU_RIGHT_OVERLAP_OFFSET = 37392,
    FT_MENU_BOTTOM_LEFT_OFFSET = 608,
    FT_MENU_TOP_RIGHT_OFFSET = 304,
    FT_MENU_BOTTOM_RIGHT_OFFSET = 912
};

/* Origine : 0x0047C030 g_FtRegionNodeChainHead. */
/* Première région à dessiner. */
static FtRegionNode *g_gfx_region_node_chain_head = NULL;


/* Origine : 0x004BCC40 g_FtRegionRenderTargetRowStrideBytes. */
/* Octets entre deux lignes de l'image de destination. */
static int g_gfx_region_render_target_row_stride_bytes;

/* Origine : 0x004BCC44 g_FtRegionRenderTarget. */
/* Premier octet de l'image de destination. */
static unsigned char *g_gfx_region_render_target;

/* Origine : 0x004BCC48 g_FtMenuCharacterRemapTable. */
/* Correspondance des couleurs et des caractères des menus vers leurs couleurs affichées. */
static unsigned char g_menu_character_remap_table[256];

/* Origine : 0x004BCD48 g_FtRegionLowerRemapMode. */
/* Mode de correspondance de la moitié basse d'un bloc. */
static int g_gfx_region_lower_remap_mode;

/* Origine : 0x004BCD4C g_FtRegionNodeChainInsertionCursor. */
/* Lien qui recevra la prochaine région ajoutée. */
static FtRegionNode **g_gfx_region_node_chain_insertion_cursor;

/* Origine : 0x004BCD50 g_FtMenuBackgroundBuffer. */
/* Contenu de MenuBkg.dat. */
static unsigned char *g_menu_background_buffer;

/* Origine : 0x004BCD54 g_FtRegionUpperRemapMode. */
/* Mode de correspondance de la moitié haute d'un bloc. */
static int g_gfx_region_upper_remap_mode;

/* Origine : 0x004BCD58 g_FtCurrentRegionRemapMode. */
/* Mode de correspondance de la région en cours de dessin. */
static int g_gfx_current_region_remap_mode;

/* Origine : 0x00401000 LoadMenuBackgroundData. */
/** Charge MenuBkg.dat et prépare la table de correspondance des caractères des menus. */
void ft_gfx_load_menu_background_data(void)
{
    char remap_pairs[17] = {
        '\301', '\365', '\303', '\275', '\304', '\276',
        '\325', '\264', '\326', '\273', '\375', '\274',
        '\300', '\275', '\302', '\364', '\0'
    };
    FtFsFile *file;
    int index;
    char source_character;

    g_gfx_region_node_chain_head = NULL;
    g_gfx_region_node_chain_insertion_cursor = &g_gfx_region_node_chain_head;

    file = ft_fs_open_read("MenuBkg.dat");
    if (file != NULL) {
        g_menu_background_buffer = (unsigned char *)calloc(sizeof(FtMenuBackgroundFile), 1);
        ft_fs_read(file, g_menu_background_buffer, sizeof(FtMenuBackgroundFile));
        ft_fs_close(file);
    }

    for (index = 0; index < 256; ++index) {
        g_menu_character_remap_table[index] = index;
    }

    index = 0;
    do {
        g_menu_character_remap_table[(unsigned char)remap_pairs[index]] =
            remap_pairs[index + 1];
        index += 2;
        source_character = remap_pairs[index];
    } while (source_character != '\0');
}

/* Origine : 0x004010F0 ResetRegionNodeChain. */
/** Libère toutes les régions enregistrées et repart d'une liste vide. */
void ft_gfx_reset_region_node_chain(void)
{
    ft_gfx_release_region_node_chain(g_gfx_region_node_chain_head);
    g_gfx_region_node_chain_head = NULL;
    g_gfx_region_node_chain_insertion_cursor = &g_gfx_region_node_chain_head;
}

/* Origine : 0x00401120 ReleaseRegionNodeChain. */
/**
 * @brief Libère une région et toutes celles qui la suivent.
 * @param node Première région, ou NULL.
 */
static void ft_gfx_release_region_node_chain(FtRegionNode *node)
{
    if (node != NULL) {
        ft_gfx_release_region_node_chain(node->next);
        free(node);
    }
}

/* Origine : 0x00401140 AppendRegionNode. */
/** @brief Ajoute une région rectangulaire à dessiner (voir region_rendering.h). */
void ft_gfx_append_region_node(
    int x,
    int logical_row,
    int width,
    int vertical_offset,
    int remap_mode)
{
    FtRegionNode *node;

    node = (FtRegionNode *)calloc(sizeof(FtRegionNode), 1);
    node->left = x;
    node->row = logical_row;
    node->right = x + width;
    node->vertical_offset = vertical_offset;
    node->remap_mode = remap_mode;
    node->next = NULL;

    *g_gfx_region_node_chain_insertion_cursor =
        node;
    g_gfx_region_node_chain_insertion_cursor =
        &node->next;
}

/*
 * Recomp : menus tracés par la carte graphique avec un pack de textures (docs/TEXTURE_PACKS_PLAN.md).
 * Une capsule y est l'image MenuBkg.dat\capsule.png (capsule_bleu.png pour la couleur des menus bleus),
 * à l'échelle d'une capsule de 160 × 38 : ses 16 premières colonnes font le bout gauche, ses 16
 * dernières le bout droit, son milieu s'étire sur la largeur de la région. Les capsules voisines ne
 * se soudent plus : chacune est entière.
 */

/** Taille d'une capsule de l'image du pack, et largeur de chacun de ses bouts, en pixels d'origine. */
enum FtRegionCapsuleImage {
    FT_REGION_CAPSULE_WIDTH = 160,
    FT_REGION_CAPSULE_HEIGHT = 38,
    FT_REGION_CAPSULE_END = 16
};

/**
 * @brief Met en attente une part d'une capsule : un rectangle de l'image du pack posé à une place.
 * @param image Rang de l'image du pack.
 * @param anchor Pixel de l'image visée où va le coin haut gauche de la capsule.
 * @param x Abscisse de la part dans la capsule à l'écran.
 * @param width Largeur de la part à l'écran.
 * @param u Abscisse de la part dans l'image d'origine.
 * @param image_part Largeur de la part dans l'image d'origine.
 * @param capsule_width Largeur de la capsule à l'écran (découpe).
 */
static void queue_capsule_part(int image, const unsigned char *anchor, int x, int width, int u, int image_part,
                               int capsule_width)
{
    FtRenderSceneSprite sprite;
    int corner;

    memset(&sprite, 0, sizeof(sprite));
    sprite.image = image;
    sprite.color = -1;
    sprite.image_width = (float)FT_REGION_CAPSULE_WIDTH;
    sprite.image_height = (float)FT_REGION_CAPSULE_HEIGHT;
    for (corner = 0; corner < 4; ++corner) {
        int right = corner & 1;
        int bottom = corner >> 1;

        sprite.x[corner] = (float)(x + (right ? width : 0));
        sprite.y[corner] = (float)(bottom ? FT_REGION_CAPSULE_HEIGHT : 0);
        sprite.u[corner] = (float)(u + (right ? image_part : 0));
        sprite.v[corner] = (float)(bottom ? FT_REGION_CAPSULE_HEIGHT : 0);
    }
    sprite.clip.left = 0;
    sprite.clip.top = 0;
    sprite.clip.right = capsule_width - 1;
    sprite.clip.bottom = FT_REGION_CAPSULE_HEIGHT - 1;
    ft_render_add_menu_sprite(&sprite, anchor, g_gfx_region_render_target_row_stride_bytes);
}

/**
 * @brief Met en attente une région en capsule du pack, si les menus sont tracés par la carte graphique et
 *        que le pack a l'image de sa couleur.
 * @param node Région.
 * @return Non nul si la capsule attend la carte graphique (ses blocs ne sont pas tracés).
 */
static int queue_capsule_sprites(const FtRegionNode *node)
{
    const unsigned char *anchor = g_gfx_region_render_target +
                                  (node->row * FT_REGION_ROW_HEIGHT + node->vertical_offset) *
                                      g_gfx_region_render_target_row_stride_bytes +
                                  node->left - 3;
    int middle = node->right - node->left;
    int image;

    if (!ft_render_takes_menu_sprite(anchor, g_gfx_region_render_target_row_stride_bytes)) {
        return 0;
    }
    /* Mode 1 : couleurs passées par la table (menus bleus, FT_REGION_REMAP_CHARACTERS). */
    image = ft_render_texture_pack_image(node->remap_mode == 1 ? "MenuBkg.dat\\capsule_bleu"
                                                                                       : "MenuBkg.dat\\capsule");
    if (image < 0) {
        return 0;
    }
    queue_capsule_part(image, anchor, 0, FT_REGION_CAPSULE_END, 0, FT_REGION_CAPSULE_END,
                       middle + 2 * FT_REGION_CAPSULE_END);
    queue_capsule_part(image, anchor, FT_REGION_CAPSULE_END, middle, FT_REGION_CAPSULE_END,
                       FT_REGION_CAPSULE_WIDTH - 2 * FT_REGION_CAPSULE_END, middle + 2 * FT_REGION_CAPSULE_END);
    queue_capsule_part(image, anchor, FT_REGION_CAPSULE_END + middle, FT_REGION_CAPSULE_END,
                       FT_REGION_CAPSULE_WIDTH - FT_REGION_CAPSULE_END, FT_REGION_CAPSULE_END,
                       middle + 2 * FT_REGION_CAPSULE_END);
    return 1;
}

/* Origine : 0x00401190 RenderRegionNodeChainToBuffer. */
/**
 * @brief Dessine toutes les régions enregistrées, avec leurs coins et leurs bords selon les régions
 *        voisines (voir region_rendering.h).
 */
void ft_gfx_render_region_node_chain_to_buffer(
    unsigned char *target_base,
    int row_stride_bytes)
{
    FtRegionNode *node;

    g_gfx_region_render_target = target_base;
    g_gfx_region_render_target_row_stride_bytes = row_stride_bytes;

    node = g_gfx_region_node_chain_head;
    while (node != NULL) {
        if (!queue_capsule_sprites(node)) {
            ft_gfx_render_region_node_with_neighbor_masks(node);
        }
        node = node->next;
    }
}

/* Origine : 0x004011C0 RenderRegionNodeWithNeighborMasks. */
/**
 * @brief Dessine une région, avec des coins et des bords choisis selon ses régions voisines.
 * @param node Région.
 */
static void ft_gfx_render_region_node_with_neighbor_masks(FtRegionNode *node)
{
    int has_top_right;
    int has_top_left;
    int has_bottom_left;
    int has_bottom_right;
    int index;

    has_top_left = 0;
    has_bottom_left = 0;
    has_top_right = 0;
    has_bottom_right = 0;
    g_gfx_current_region_remap_mode = node->remap_mode;

    for (index = 0; index < FT_REGION_FILL_ROWS; ++index) {
        ft_gfx_fill_region_span_with_byte(
            g_gfx_region_render_target
                + (node->row * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset + index + 8)
                    * g_gfx_region_render_target_row_stride_bytes
                + node->left + 13,
            node->right - node->left,
            g_menu_background_buffer[FT_MENU_FILL_VALUES_OFFSET + index]);
    }

    {
        int right_delta;
        int left_delta;
        FtRegionNode *other;

        other = g_gfx_region_node_chain_head;
        while (other != NULL) {
            if (other != node) {
                left_delta = other->left - node->left;
                right_delta = other->right - node->right;

                if (node->row - other->row == 1) {
                    g_gfx_region_upper_remap_mode = other->remap_mode;
                    g_gfx_region_lower_remap_mode = g_gfx_current_region_remap_mode;

                    if (left_delta >= -13 && left_delta <= 13 && !has_top_left) {
                        if (left_delta < 0) {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_menu_background_buffer + FT_MENU_LEFT_SHIFTED_OFFSET
                                    - left_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_gfx_region_render_target_row_stride_bytes
                                    + node->left - FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target_row_stride_bytes);
                        } else {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_menu_background_buffer + FT_MENU_LEFT_NEAR_OFFSET
                                    + left_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_gfx_region_render_target_row_stride_bytes
                                    + node->left + left_delta
                                    - FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target_row_stride_bytes);
                        }
                        has_top_left = 1;
                    }

                    if (left_delta < -13
                        && node->left - other->right < -2) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_menu_background_buffer + FT_MENU_LEFT_FAR_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_gfx_region_render_target
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_gfx_region_render_target_row_stride_bytes
                                + node->left,
                            g_gfx_region_render_target_row_stride_bytes);
                        has_top_left = 1;
                    }

                    if (left_delta > 13
                        && other->left - node->right < -2) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_menu_background_buffer + FT_MENU_LEFT_OVERLAP_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_gfx_region_render_target
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_gfx_region_render_target_row_stride_bytes
                                + node->left + left_delta,
                            g_gfx_region_render_target_row_stride_bytes);
                    }

                    if (right_delta >= -15 && right_delta <= 15 && !has_top_right) {
                        if (right_delta < 0) {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_menu_background_buffer + FT_MENU_RIGHT_SHIFTED_OFFSET
                                    - right_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_gfx_region_render_target_row_stride_bytes
                                    + node->right + right_delta + 13,
                                g_gfx_region_render_target_row_stride_bytes);
                        } else {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_menu_background_buffer + FT_MENU_RIGHT_NEAR_OFFSET
                                    + right_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_gfx_region_render_target
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_gfx_region_render_target_row_stride_bytes
                                    + node->right + 13,
                                g_gfx_region_render_target_row_stride_bytes);
                        }
                        has_top_right = 1;
                    }

                    if (right_delta > 15
                        && node->right - other->left > -1) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_menu_background_buffer + FT_MENU_RIGHT_FAR_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_gfx_region_render_target
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_gfx_region_render_target_row_stride_bytes
                                + node->right + 13,
                            g_gfx_region_render_target_row_stride_bytes);
                        has_top_right = 1;
                    }

                    if (right_delta < -15
                        && other->right - node->left > -1) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_menu_background_buffer + FT_MENU_RIGHT_OVERLAP_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_gfx_region_render_target
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_gfx_region_render_target_row_stride_bytes
                                + node->right + right_delta + 13,
                            g_gfx_region_render_target_row_stride_bytes);
                    }
                }

                /* Test indépendant du précédent, comme dans l'original. */
                if (node->row - other->row == -1) {
                    if (left_delta >= -13 && left_delta <= 13 && !has_bottom_left) {
                        has_bottom_left = 1;
                    }
                    if (right_delta >= -15 && right_delta <= 15 && !has_top_right) {
                        has_bottom_right = 1;
                    }
                }
            }
            other = other->next;
        }
    }

    g_gfx_region_upper_remap_mode = g_gfx_current_region_remap_mode;
    g_gfx_region_lower_remap_mode = g_gfx_current_region_remap_mode;

    if (!has_top_left) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_menu_background_buffer,
            16, FT_REGION_ROW_HEIGHT,
            g_gfx_region_render_target
                + (node->row * FT_REGION_ROW_HEIGHT + node->vertical_offset)
                    * g_gfx_region_render_target_row_stride_bytes
                + node->left - 3,
            g_gfx_region_render_target_row_stride_bytes);
    }
    if (!has_bottom_left) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_menu_background_buffer + FT_MENU_BOTTOM_LEFT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_gfx_region_render_target
                + ((node->row + 1) * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset)
                    * g_gfx_region_render_target_row_stride_bytes
                + node->left - 3,
            g_gfx_region_render_target_row_stride_bytes);
    }
    if (!has_top_right) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_menu_background_buffer + FT_MENU_TOP_RIGHT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_gfx_region_render_target
                + (node->row * FT_REGION_ROW_HEIGHT + node->vertical_offset)
                    * g_gfx_region_render_target_row_stride_bytes
                + node->right + 13,
            g_gfx_region_render_target_row_stride_bytes);
    }
    if (!has_bottom_right) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_menu_background_buffer + FT_MENU_BOTTOM_RIGHT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_gfx_region_render_target
                + ((node->row + 1) * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset)
                    * g_gfx_region_render_target_row_stride_bytes
                + node->right + 13,
            g_gfx_region_render_target_row_stride_bytes);
    }
}

/* Conventions des deux primitives de dessin : le mode 1 passe chaque couleur par
 * g_menu_character_remap_table, la couleur 0 est transparente dans un bloc, et un bloc se
 * partage en 10 lignes hautes et 9 basses, chacune avec son mode de correspondance. */
enum FtRegionPixelConvention {
    FT_REGION_REMAP_CHARACTERS = 1,
    FT_REGION_TRANSPARENT_INDEX = 0,
    FT_REGION_UPPER_ROWS = 10
};

/* Origine : 0x004016D0 FillRegionSpanWithByte. */
/**
 * @brief Remplit des octets avec une couleur, passée par la table de correspondance selon le mode.
 * @param destination Premier octet.
 * @param count Nombre d'octets.
 * @param value Couleur.
 */
static void ft_gfx_fill_region_span_with_byte(
    unsigned char *destination,
    int count,
    unsigned char value)
{
    if (g_gfx_current_region_remap_mode == FT_REGION_REMAP_CHARACTERS) {
        if (count > 0) {
            do {
                destination[0] = g_menu_character_remap_table[value];
                ++destination;
                --count;
            } while (count != 0);
        }
        return;
    }

    if (count > 0) {
        memset(destination, (signed char)value, (size_t)count);
    }
}

/* Origine : 0x00401730 BlitVerticallyFlippedMaskedRegionBlock. */
/**
 * @brief Copie un bloc masqué de bas en haut dans l'image de destination.
 * @param source Bloc.
 * @param source_row_stride Longueur d'une ligne du bloc, en octets.
 * @param source_row_count Nombre de lignes.
 * @param destination Image de destination.
 * @param destination_row_stride Longueur d'une ligne de destination, en octets.
 */
static void ft_gfx_blit_vertically_flipped_masked_region_block(
    const unsigned char *source,
    int source_row_stride,
    int source_row_count,
    unsigned char *destination,
    int destination_row_stride)
{
    int row;
    int column;
    const unsigned char *input;
    unsigned char pixel;

    source += (source_row_count - 1) * source_row_stride;
    if (g_gfx_region_upper_remap_mode == FT_REGION_REMAP_CHARACTERS) {
        for (row = 0; row < FT_REGION_UPPER_ROWS; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] =
                        g_menu_character_remap_table[pixel];
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    } else {
        for (row = 0; row < FT_REGION_UPPER_ROWS; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] = pixel;
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    }

    if (g_gfx_region_lower_remap_mode == FT_REGION_REMAP_CHARACTERS) {
        for (; row < FT_REGION_ROW_HEIGHT; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] =
                        g_menu_character_remap_table[pixel];
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    } else {
        for (; row < FT_REGION_ROW_HEIGHT; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] = pixel;
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    }
}

/* Origine : 0x00401840 ReleaseMenuBackgroundData. */
/** Libère les données de MenuBkg.dat. */
void ft_gfx_release_menu_background_data(void)
{
    free(g_menu_background_buffer);
}
