# iPad 4 Wi-Fi (p103 / iPad3,6, A6X / S5L8955X) — Linux bring-up status

Device-support summary for Orchard Linux on the iPad 4 Wi-Fi. Status reflects
on-device testing. This is a shareable overview: it contains no keys, no
firmware internals, and no host-specific configuration.

Legend: ✓ works (tested) · ◐ driver/hardware present, function test pending ·
✗ not supported yet · ⏸ deliberately not attempted.

## Works (tested on device)
| Feature | Notes |
|---|---|
| 3D GPU (Mesa) | Full 3D acceleration, 0 MMU faults over many hours of desktop + stress use. |
| Charging | Charges from a wall charger (BC1.2 DCP, 1.5 A negotiated) and from a Mac port. Reaches 100%. Needs a good data-capable Lightning cable; a bad cable limits current and drops the USB link. |
| Battery UI | Battery turns green with a lightning glyph while charging (bar + lock screen). |
| Screen-off idle + touch-to-wake | Backlight (incl. WLED) powers fully off on idle; any touch wakes it. |
| Dynamic CPU frequency | s5l-cpufreq + ondemand, steps 600/1008/1200/1392 MHz; idles at 600 MHz most of the time, scales to max under load. |
| Bluetooth | Broadcom controller (BR/EDR + LE) powers up and answers; LE scan discovers nearby devices. (Controller address is a BCM default placeholder; real OTP address not yet loaded.) |
| Accelerometer | Reads gravity correctly (1.00 g). |
| Gyroscope | Live readings (zero-rate bias at rest, software-calibratable). |
| Compass (magnetometer) | Live earth-field vector (heading needs calibration). |
| Internal USB host | Root hub + HSIC host live (Wi-Fi/BT combo attaches over it). |
| Wi-Fi | Up and stable (used for all remote work). |

## Present but function test pending
| Feature | Notes |
|---|---|
| Physical buttons | gpio-keys (volume/power/home) + the side switch are registered; press test pending. |
| Microphone / headphone jack | Two ALSA cards: speakers, and a CS42L81 codec with headphone playback + mic capture; headset input device present. Playback/record test pending. |
| Light sensor | tsl2581/tsl2583 bound but reads 0 counts so far (dark environment or ADC not enabled); needs a lit-environment test. |
| External USB host | Controller is OTG-capable; external host on the Lightning port needs a Lightning-USB adapter + role switch (gives up charging on that port). |

## Not supported yet (real driver work)
| Feature | Notes |
|---|---|
| Hardware video decode | A6X has a dedicated H.264 unit, but there is no Linux driver; video currently decodes in software (CPU). A from-scratch driver project. |
| Standalone boot (no computer) | Under research. The tethered boot works today. |
| Suspend (s2idle) | Kernel has the cpuidle pieces (mem_sleep=[s2idle]); full-system suspend untested (USB-gadget/Wi-Fi/touch resume risk). |

## Platform / optimization notes
- RAM: 1 GB. zram swap configured (aggressive swappiness, ~2:1 compression) and
  healthy at idle. Browser pressure is the main concern; graceful OOM handling
  (systemd-oomd with a user-slice pressure policy) is the recommended next step.
- Root filesystem lives on an internal flash partition (read-only mount by the
  initrd). Writing to the internal NAND from Linux is deliberately not done:
  the flash translation layer below the Linux volume is not qualified for safe
  writes, so the device is kept read-only to protect the iOS volumes.
