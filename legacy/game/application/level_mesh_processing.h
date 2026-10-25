#ifndef FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H
#define FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H

/*
 * Routines of level_mesh_processing.c called by the race session.
 */

void ReleaseNestedAllocationRecordTable(void);
void ReleaseSessionResourceCollection(void);
void BuildNestedAllocationRecordFromLevelMesh(
    unsigned int *mesh_record,
    int mode);

#endif /* FUNTRACKS_APPLICATION_LEVEL_MESH_PROCESSING_H */
