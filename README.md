# cnfx-motor-lib

Bibliothèque de commande moteur et firmware pour les cartes CNFX dev-dc-drv et
quad-dc-drv. La bibliothèque et le firmware des cartes se trouvent dans le même
dépôt. La bibliothèque reste importable depuis n'importe quel autre projet
PlatformIO.

La bibliothèque de transport CAN est [cnfx-can](https://github.com/Valrobotik/cnfx-can).
La bibliothèque possède le message de commande moteur et l'API `Motor` côté
client. Les plans de brochage propres aux cartes et le code de sortie DRV8837 se
trouvent dans les dossiers `firmware/`.

## Firmware

| Carte | Dossier | Canaux |
| --- | --- | --- |
| CNFX Dev DC Driver 1 | `firmware/cnfx-dev-dc-drv-1` | 2 |
| CNFX DC Quad Driver 1 | `firmware/cnfx-dc-quad-drv-1` | 4 |

La révision 01 de la carte quad utilise PB15 comme pont de routage sur
`/IN1_3`. PB8 (TIM4_CH3) est la broche timer qui pilote le DRV8837. Le firmware
laisse PB15 en entrée et ne la configure jamais en sortie.

## API utilisateur

```cpp
#include <cnfx_can/cnfx_can.h>
#include <cnfx_motor/motor.h>

using cnfx::can::CanController;
using cnfx::motor::Motor;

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

- `Motor(can, node, channel)` prend le nœud et le canal. Sur la carte dev, les
  canaux 0 et 1 commandent DC_1 et DC_2. Sur la carte quad, les canaux 0 à 3
  commandent M1 à M4.
- `set_speed(percent)` et `set_pwm(percent)` règlent le rapport cyclique PWM en
  pourcentage. Le firmware utilise `constrain` et `map` d'Arduino pour ramener
  `-100..+100` dans `0..255`.
- `stop()` appelle `set_speed(0)`. Le firmware met les deux broches IN à l'état
  bas (roue libre).

Les cartes dc-drv n'ont pas de codeur, donc `set_speed` est un pourcentage de PWM
et le message sur le bus transporte `mode = PWM`. Les cartes à asservissement
exposeront leur propre `set_speed` en rad/s et un `set_position` en rad, avec la
même enveloppe de message.

## Message sur le bus

Le message est défini dans `include/cnfx_motor/messages.h`.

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

Les firmwares dc-drv acceptent uniquement `PWM`. `SPEED` et `POSITION` sont
ignorés tant qu'une carte à asservissement ne les implémente pas. Aucun
`static_assert` n'est répété ici. La macro `CAN_STRUCT` de `cnfx-can` vérifie la
taille, la copie triviale et la plage d'identifiants sur 11 bits.

## Importer dans un autre projet

```ini
lib_deps =
	https://github.com/Valrobotik/cnfx-can.git
	https://github.com/Valrobotik/cnfx-motor-lib.git
```
