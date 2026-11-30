# Common FPS v1.2.7 — overlay on/off test

Candidate only. Stable v1.2.6 and repo.json are unchanged.

The settings page adds an independent FPS counter on/off switch. Save via Cross on Save or OPTIONS. The config key enabled defaults to 1 for existing configs, persists atomically, and is separate from show_label (digits-only). The controller sends the setting in a previously reserved zero byte in the existing 44-byte v2 packet. The renderer blanks both existing labels, including Loading, through the already used Text setter; no new Mono property, process stop, hook, reinjection or game memory operation is introduced. Sampling and the settings server continue while hidden. All firmware routes and DCE-only game sampling remain intact.

Fully reboot and disable the old payload autoload before loading the candidate. Do not run ELF and plugin together. On a firmware with the Media shortcut, open Common FPS, turn off the counter and Save; return to a running game and verify no FPS text/digits/Loading. Reopen settings, turn on and Save; verify FPS returns. Repeat with digits-only mode, game switching and restart. Verify colors/position remain intact. Collect /data/CommonFPS/CommonFPS.log and CommonFPS_shellui.log if needed.

FW12+ Media launcher installation remains unsupported. On those firmwares, testing the toggle requires an existing working local settings entry point (http://127.0.0.1:39029/ on the console) or an offline config test before activation. No new launcher support is claimed. Runtime validation is pending; do not publish to stable or the Payload Manager catalog before user approval.
