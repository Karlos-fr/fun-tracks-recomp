#ifndef FUNTRACKS_APPLICATION_H
#define FUNTRACKS_APPLICATION_H

int InitializeApplicationSubsystems(void);
void RequestMainWindowClose(void);
int InitializeGameLifecycle(void);
int ShutdownGameLifecycle(void);
int InitializeDebugLog(void);

#endif /* FUNTRACKS_APPLICATION_H */
