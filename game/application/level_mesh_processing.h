/**
 * @file level_mesh_processing.h
 * @brief Enregistrements tirés des maillages du circuit.
 */
#ifndef FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H
#define FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H


/** Libère la table des enregistrements des maillages du circuit. */
void ft_app_release_nested_allocation_record_table(void);

/**
 * @brief Recomp (docs/MATERIALS_PLAN.md) : déclare au rendu les faces dont les animations du circuit
 *        font glisser la texture, c'est-à-dire l'eau.
 */
void ft_app_declare_water_faces(void);
/** Libère les ressources de la session de course. */
void ft_app_release_session_resource_collection(void);
/**
 * @brief Construit l'enregistrement d'un maillage du circuit : pour chaque position, la liste des faces des
 *        objets du mode demandé qui tombent dans sa case de 16384 unités, avec ses coordonnées et ses images.
 * @param mesh_record Maillage du circuit.
 * @param mode Mode des objets retenus (champ user_08 des objets).
 */
void ft_app_build_nested_allocation_record_from_level_mesh(
    unsigned int *mesh_record,
    int mode);

#endif /* FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H */
