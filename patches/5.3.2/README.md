# 5.3.2 replay modules

Official base: 63f379494f2a95a49a977b235e5f48f06e883877
Target: a0aa711ac24024885cfd02654650ae6a69b8b3fb

Apply in historical port order (08/09 before EE because shared files were integrated in that order):

- `08-smart-file-selection.patch`
- `09-smart-preview.patch`
- `01-peer-filter-engine.patch`
- `02-shadow-ban-engine.patch`
- `03-peer-protection-integration.patch`
- `04-dialog-geometry-state.patch`
- `05-update-feed-branding.patch`
- `06-build-release.patch`
- `07-misc-ux-and-rss.patch`
- `10-windows-ci.patch`
- `11-enhanced-x-branding.patch`

Patches generated from GitHub commit comparisons; actual git apply and tree equality not yet verified. Historical modules retained. Documentation and patch archives excluded from replay; source, tests, packaging and workflows included. Module 10 includes disabling unrelated automatic workflows.
