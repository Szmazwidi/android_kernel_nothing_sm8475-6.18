# Pong co-development record

[Szmazwidi](https://github.com/Szmazwidi) and OpenAI Codex jointly developed
the local Nothing Phone (2) port. This record credits Szmazwidi for
kernel integration, ACK reconciliation and on-device testing.
The table links the shared integration work to the historical commits
whose original Git author lists did not include that contribution.

This record preserves the historical commit objects. Authors of the
underlying Android, Linux and vendor changes retain their credit.
Original notices, references and sign-offs remain in the linked revisions.

Four entries used the local Git identity Pong Integration during the
6.18.66 merge. That label identifies the port integration work. Thinh
Nguyen authored the upstream DWC3 fixes. Bean Huo's UFS commits retain
their own authorship in the history. The integration record covers
Pong adaptations and testing.

| Commit | Original Git author | Integration work |
| --- | --- | --- |
| [92ef893db8c9](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/92ef893db8c9e027dd7f739857fff7f61571aa3c) | OpenAI Codex | driver core: do not advertise a probe after supplier deferral |
| [687481d94b25](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/687481d94b25067a438162e6547caa30f0f82ade) | OpenAI Codex | PM: wakeup_reason: publish consistent durations for the completed suspend |
| [f22902a4b619](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/f22902a4b619272a69192344b8a50bf54e14f0d4) | OpenAI Codex | PM: devfreq: fall back to the previous frequency after a failed read |
| [211077fd417d](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/211077fd417df41dc013375ab9e8580510b31a65) | OpenAI Codex | scsi: ufs: preserve the nominal maximum when rounding a legacy rate |
| [852eec411173](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/852eec4111738e340ddd07e3fa9a69bf2aa2336e) | OpenAI Codex | usb: dwc3: integrate stable endpoint recovery with the Pong ACK layout |
| [8360c9b31952](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/8360c9b319529bb091649af7fb4ee24318fbf55d) | OpenAI Codex | kleaf: retain Pong R7 selftest inputs, QCOM symbol list and release suffix |
| [c5098c7ca4d9](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/c5098c7ca4d9d27b672586c244e48c56a98a1b5d) | Pong Integration | usb: dwc3: retain coherent ACK baseline pending recovery port |
| [10a6969cd679](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/10a6969cd6795c7a75a4ca84f08baaafbaadc614) | Pong Integration | io_uring: adapt multishot timeout cancellation to ACK |
| [019c6e648953](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/019c6e6489530108e1d46de39a935316277bbc95) | Pong Integration | sched: restore Android available_idle_cpu prototype |
| [47def2175cdb](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/47def2175cdb1a622b64576ef0212c38395965ca) | Pong Integration | Merge Linux v6.18.66 into Pong Android 17 |
| [7c870eb605a7](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/7c870eb605a7e2b767b3e52f86ea1e0d7bc897f9) | OpenAI Codex | Pong: restore the v6.18.63 IR release cleanup |
| [e53a632c13c1](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/e53a632c13c10acd995516a2ee5dbf6283ef1943) | OpenAI Codex | Pong: reconcile conntrack expectation helpers with Linux 6.18.63 |
| [63679f6494b6](https://github.com/Szmazwidi/android_kernel_nothing_sm8475-6.18/commit/63679f6494b6b8992c49351acedadda79f049c26) | OpenAI Codex | Pong: reconcile stable net and xHCI callers with 6.18.63 headers |
