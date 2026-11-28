# cnfx-motor-lib

Bibliothèque de commande moteur et firmware pour les cartes CNFX dev-dc-drv et
quad-dc-drv. La bibliothèque et le firmware des cartes se trouvent dans le même
dépôt. La bibliothèque reste importable depuis n'importe quel autre projet
PlatformIO.

La bibliothèque de transport CAN est [cnfx-can](https://github.com/Valrobotik/cnfx-can).
La bibliothèque possède le message de commande moteur et l'API `Motor` côté
client. Le plan de brochage propre à la carte et le code de sortie DRV8837 se
trouvent dans le dossier `firmware`.

## API utilisateur

```cpp
#include <cnfx_can/cnfx_can.h>
#include <cnfx_dc_drv/dc_drv.h>

using cnfx::can::CanController;
using cnfx::dcdrv::Motor;

CanController can;
Motor motor(can, 1, 0);   // nœud 1 de la carte, canal 0

void setup() {
  can.begin(GPIO_NUM_11, GPIO_NUM_12);  // exemple ESP32 (RX, TX)
  motor.set_speed(50);                  // PWM à 50 %
}

void loop() {
  can.poll();
}
```

- `Motor(can, node, channel)` prend le nœud et le canal. Le canal 0 correspond à
  DC_1 et le canal 1 à DC_2.
- `set_speed(percent)` et `set_pwm(percent)` règlent le rapport cyclique PWM en
  pourcentage. Le firmware utilise `constrain` et `map` d'Arduino pour ramener
  `-100..+100` dans `0..255`.
- `stop()` appelle `set_speed(0)`. Le firmware met les deux broches IN à l'état
  bas (roue libre).

La carte dc-drv n'a pas de codeur, donc `set_speed` est un pourcentage de PWM et
le message sur le bus transporte `mode = PWM`. Les cartes à asservissement
exposeront leur propre `set_speed` en rad/s et un `set_position` en rad, avec la
même enveloppe de message.

## Message sur le bus

Le message est défini dans `include/cnfx_dc_drv/messages.h`.

```cpp
CAN_STRUCT(t_command, cnfx::can::make_id(1, 0),
  uint8_t node;
  uint8_t channel;
  Mode mode;
  float value;
);
```

`Mode` prend les valeurs `PWM = 0` (pourcentage), `SPEED = 1` (rad/s) et
`POSITION = 2` (rad).

Le firmware dc-drv accepte uniquement `PWM`. `SPEED` et `POSITION` sont ignorés
tant qu'une carte à asservissement ne les implémente pas. Aucun `static_assert`
n'est répété ici. La macro `CAN_STRUCT` de `cnfx-can` vérifie la taille, la
copie triviale et la plage d'identifiants sur 11 bits.

## Importer dans un autre projet

```ini
lib_deps =
	https://github.com/Valrobotik/cnfx-can.git
	https://github.com/Valrobotik/cnfx-motor-lib.git
```
