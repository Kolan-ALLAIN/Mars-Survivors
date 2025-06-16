#include "projectiles/robotdisablingmissile.h"
#include "game.h"
#include "buildings/building.h"
#include <cmath>
#include <limits>
#include <QDebug>

/**
 * @brief Constructor for RobotDisablingMissile
 * @param game Pointer to the current game instance
 * @param damage Damage dealt by the missile
 * @param buildX Initial X coordinate of the missile
 * @param buildY Initial Y coordinate of the missile
 * @param width Width of the missile
 * @param height Height of the missile
 * @param itsTarget Target building the missile is aiming for
 */
RobotDisablingMissile::RobotDisablingMissile(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget)
    : EnemyProjectile(game, damage, buildX, buildY, width, height, itsTarget)
{
    speed = 100.0;  ///< Slightly slower than EnemyBullet
}

/**
 * @brief Destructor for RobotDisablingMissile
 */
RobotDisablingMissile::~RobotDisablingMissile() {}

/**
 * @brief Updates the missile's position and handles its effect on the target
 * @param dt Time delta since last update (in seconds)
 */
void RobotDisablingMissile::update(double dt)
{
    if (finished) return;

    /**
     * @brief If missile already hit target and the building is disabled,
     *        count time and re-enable the building after 4 seconds
     */
    if (touched) {
        if (disabledTarget && disabledTarget->isDisabled()) {
            disableTimer += dt;
            if (disableTimer >= 4.0) {
                disabledTarget->setDisabledState(false);
                disabledTarget = nullptr;
                finished = true;
            }
        } else {
            finished = true;
        }
        return;
    }

    /**
     * @brief Check if the target building is still valid (not broken)
     */
    if (!target || target->isBroken()) {
        touched = true;
        finished = true;
        return;
    }

    // Calculate center coordinates of missile and target
    double centerBulletX = x + w / 2.0;
    double centerBulletY = y + h / 2.0;
    double centerTargetX = target->getX() + target->getWidth() / 2.0;
    double centerTargetY = target->getY() + target->getHeight() / 2.0;

    double dx = centerTargetX - centerBulletX;
    double dy = centerTargetY - centerBulletY;
    double distance = std::sqrt(dx * dx + dy * dy);
    double stepDistance = speed * dt;

    /**
     * @brief If missile reaches the target within this update step,
     *        disable the building and mark missile as touched
     */
    if (distance <= stepDistance) {
        target->setDisabledState(true);
        disabledTarget = target;
        touched = true;
        disableTimer = 0.0;
    } else {
        if (distance > std::numeric_limits<double>::epsilon()) {
            double dirX = dx / distance;
            double dirY = dy / distance;
            x += dirX * stepDistance;
            y += dirY * stepDistance;
        } else {
            touched = true;
        }
    }
}

/**
 * @brief Checks if the missile's effect is finished
 * @return true if missile has impacted and the disabled state duration is over
 */
bool RobotDisablingMissile::isFinished() const {
    return touched && (!disabledTarget || disableTimer >= 5.0);
}
