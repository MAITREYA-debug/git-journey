
import pygame

pygame.init()

screen = pygame.display.set_mode((450, 800))
pygame.display.set_caption("Doodle Jump")

clock = pygame.time.Clock()
running = True
dt = 0

Player_pos = pygame.Vector2(225, 400)

while running:

    # 1. Event handling
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Background
    screen.fill("cyan")

    # 3. Player
    pygame.draw.rect(
        screen, "red",
        (Player_pos.x, Player_pos.y, 40, 20)
    )

    # 4. Platform
    pygame.draw.rect(
        screen, "green",
        (screen.get_width() - 60, screen.get_height() - 40, 40, 20)
    )

    # 5. Player movement
    keys = pygame.key.get_pressed()

    if keys[pygame.K_a]:
        Player_pos.x -= 300 * dt

    if keys[pygame.K_d]:
        Player_pos.x += 300 * dt

    # 6. Screen wrapping
    if Player_pos.x < -40:
        Player_pos.x = screen.get_width()

    if Player_pos.x > screen.get_width():
        Player_pos.x = -40

    # 7. Vertical movement (temporary)
    Player_pos.y += 100 * dt

    # 8. Display update
    pygame.display.flip()

    # 9. Frame rate
    dt = clock.tick(60) / 1000

pygame.quit()
