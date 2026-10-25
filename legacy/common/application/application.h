#ifndef FUNTRACKS_APPLICATION_H
#define FUNTRACKS_APPLICATION_H

int ft_app_initialize_application_subsystems(void);
void ft_app_request_main_window_close(void);
int ft_app_initialize_game_lifecycle(void);
int ft_app_shutdown_game_lifecycle(void);
int ft_diag_initialize_debug_log(void);

#endif /* FUNTRACKS_APPLICATION_H */
