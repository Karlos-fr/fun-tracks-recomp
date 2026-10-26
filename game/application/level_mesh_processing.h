#ifndef FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H
#define FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H

/*
 * Routines of level_mesh_processing.c called by the race session.
 */

void ft_app_release_nested_allocation_record_table(void);
void ft_app_release_session_resource_collection(void);
void ft_app_build_nested_allocation_record_from_level_mesh(
    unsigned int *mesh_record,
    int mode);

#endif /* FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H */
