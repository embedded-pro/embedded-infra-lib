<!-- markdownlint-disable MD024 -->

# amp-embedded-infra-lib Changelog

All notable changes to this project will be documented in this file.


The format is based on [Keep a Changelog](http://keepachangelog.com/en/1.0.0/)

## [8.0.0](https://github.com/embedded-pro/embedded-infra-lib/compare/v7.2.0...v8.0.0) (2026-12-28)


### ⚠ BREAKING CHANGES

* **hal:** hal::WatchdogQemu no longer takes onExpired nor the feed and expiration settings; construct a services::EventLoopWatchdog on top of it.
* **drivers:** SetReset(true) now drives the reset pin high instead of low, and the reset pin starts low. Boards that inverted RESET to match the old behaviour must drop the inversion.
* **hal:** implementations and callers of the PWM interfaces pass hal::FractionalPercent instead of hal::Percent.
* **ble:** GapCentral implementations must provide SetDataLength and SetPhy. GapDataLength carries maxTxOctets and maxTxTime, so it must now be constructed with a value; GapDataLength::Maximum builds the longest payload for a PHY.
* **ble:** IoCapabilitiesEnum values are renumbered in GapCentral.proto and GapPeripheral.proto. Ports that persist or transmit these values must remap them.
* GattClient, GattClientObserver, GattClientDiscovery, GattClientDiscoveryObserver, GattClientCharacteristicOperations, GattClientStackUpdateObserver, AttMtuExchange and AttMtuExchangeObserver are removed in favour of GattClientConnection, GattClientConnectionObserver and GattClientUpdateObserver. GattClient.hpp is replaced by GattClientConnection.hpp and GattClientCharacteristic.hpp.
* GapPeripheral::SetAdvertisementData, SetScanResponseData, Advertise, Standby and SetConnectionParameters take an onDone callback and return GapRequestStatus instead of void.
* sesame stack which does not execute in interrupt context ([#514](https://github.com/embedded-pro/embedded-infra-lib/issues/514))
* refactor adc to support multiple samples ([#530](https://github.com/embedded-pro/embedded-infra-lib/issues/530))
* generic pairing/bonding classes updated ([#330](https://github.com/embedded-pro/embedded-infra-lib/issues/330))
* ble interface improvements ([#300](https://github.com/embedded-pro/embedded-infra-lib/issues/300))

### Features

* Add 256bit ecdsa key support for upgrade pack builder ([#657](https://github.com/embedded-pro/embedded-infra-lib/issues/657)) ([a72b4d4](https://github.com/embedded-pro/embedded-infra-lib/commit/a72b4d4a85df0a207675c64a09c630d59a26b20c))
* Add a display interface and an SSD2119 driver for the BOOSTXL-K350QVG-S1 ([#158](https://github.com/embedded-pro/embedded-infra-lib/issues/158)) ([e8f0b1a](https://github.com/embedded-pro/embedded-infra-lib/commit/e8f0b1a184f44c9429cf3fef66bf5a3cc9416898))
* Add a touch screen interface and an STMPE811 driver ([#168](https://github.com/embedded-pro/embedded-infra-lib/issues/168)) ([5be963e](https://github.com/embedded-pro/embedded-infra-lib/commit/5be963e8b46a0d86bf360f51a88090e6a564a6e8))
* Add a WM8994 audio output driver with volume and mute ([#162](https://github.com/embedded-pro/embedded-infra-lib/issues/162)) ([c4be77c](https://github.com/embedded-pro/embedded-infra-lib/commit/c4be77cc5aac7eb16f9ed119fcad9b4521005f77))
* Add aes ecb and cmac ([#15](https://github.com/embedded-pro/embedded-infra-lib/issues/15)) ([5b201c6](https://github.com/embedded-pro/embedded-infra-lib/commit/5b201c62a0befb376e4dd691424b900d009fa867))
* Add CMSDK watchdog driver for the QEMU MPS2 machines ([#139](https://github.com/embedded-pro/embedded-infra-lib/issues/139)) ([8d40117](https://github.com/embedded-pro/embedded-infra-lib/commit/8d40117fbc7e8e6dd62405bdf88e5bd601b1a28b))
* Add connection factory with name resolver mbed tls ([#536](https://github.com/embedded-pro/embedded-infra-lib/issues/536)) ([af200d2](https://github.com/embedded-pro/embedded-infra-lib/commit/af200d2262340ed065ed36dade63ea9639210231))
* Add custom clang-format file support ([#668](https://github.com/embedded-pro/embedded-infra-lib/issues/668)) ([3653875](https://github.com/embedded-pro/embedded-infra-lib/commit/3653875fa54af2f6c5f610e07177a044821c3b86))
* Add display controller and blitter interfaces, an ILI9341 driver and two panel boards ([#163](https://github.com/embedded-pro/embedded-infra-lib/issues/163)) ([495ab2a](https://github.com/embedded-pro/embedded-infra-lib/commit/495ab2a55d84d80430f3fdb316532826cdae2695))
* Add ExecuteUntil to event dispatchers, add EventDispatcherThreadAware ([#526](https://github.com/embedded-pro/embedded-infra-lib/issues/526)) ([d05d1f3](https://github.com/embedded-pro/embedded-infra-lib/commit/d05d1f3fb8272ebe48407cfa42cfe9c938683106))
* Add FlashHeterogenous ([#549](https://github.com/embedded-pro/embedded-infra-lib/issues/549)) ([a0deadb](https://github.com/embedded-pro/embedded-infra-lib/commit/a0deadb8bd6800b1cda2a1c28f3f4d2713b37c04))
* Add generic Cortex-M layer (startup, interrupts, fault tracer) ([#95](https://github.com/embedded-pro/embedded-infra-lib/issues/95)) ([b1056e8](https://github.com/embedded-pro/embedded-infra-lib/commit/b1056e80ab5376d7e4ee821c5b3c5680bc01f751))
* Add generic finite state machine as services/fsm ([#140](https://github.com/embedded-pro/embedded-infra-lib/issues/140)) ([edeb62c](https://github.com/embedded-pro/embedded-infra-lib/commit/edeb62c297e22604c76573289621d16613544f85))
* Add L3GD20 gyroscope driver with FIFO, self-test, and threshold support ([#137](https://github.com/embedded-pro/embedded-infra-lib/issues/137)) ([fd11f72](https://github.com/embedded-pro/embedded-infra-lib/commit/fd11f721f97088cad4f9d0b8dd8715da4a1cd0b2))
* Add LowPriorityInterrupt and DataWatchpointAndTrace ([#99](https://github.com/embedded-pro/embedded-infra-lib/issues/99)) ([8614b49](https://github.com/embedded-pro/embedded-infra-lib/commit/8614b493e1d63b5b149862a90dad2a3ca36fb237))
* Add LSM303DLHC IMU driver with RegisterStepRunner abstraction ([#135](https://github.com/embedded-pro/embedded-infra-lib/issues/135)) ([245ba3d](https://github.com/embedded-pro/embedded-infra-lib/commit/245ba3d3f33c74ae1e8455d07f05bedd78a2641f))
* Add MPU-9250 IMU driver with core, FIFO, polling, and self-test support ([#116](https://github.com/embedded-pro/embedded-infra-lib/issues/116)) ([0d4bc41](https://github.com/embedded-pro/embedded-infra-lib/commit/0d4bc4133a33d6936ac9fcbfd463f4331adb3ba7))
* Add Nordic UART Service profile implementation for BLE ([#138](https://github.com/embedded-pro/embedded-infra-lib/issues/138)) ([1a31d45](https://github.com/embedded-pro/embedded-infra-lib/commit/1a31d45ad7c6bb0f33aac5ad3b42bc7157f02fb9))
* Add NotifyingSharedOptional::OnAllocatable overload ([#667](https://github.com/embedded-pro/embedded-infra-lib/issues/667)) ([cb37f67](https://github.com/embedded-pro/embedded-infra-lib/commit/cb37f67e787ef608dfe7f60aa5df67b05aa71508))
* Add osal/threadx/EventDispatcherThreadX ([#637](https://github.com/embedded-pro/embedded-infra-lib/issues/637)) ([8c66ddd](https://github.com/embedded-pro/embedded-infra-lib/commit/8c66dddb6d6efa5d25d097f5c7ffbc74b8362dc9))
* Add protobuf/echo/ProtoMessageBuilder ([#416](https://github.com/embedded-pro/embedded-infra-lib/issues/416)) ([f5260dd](https://github.com/embedded-pro/embedded-infra-lib/commit/f5260dd65ae4adfea14755dfef04a18074441951))
* Add Segger RTT tracing output option ([#572](https://github.com/embedded-pro/embedded-infra-lib/issues/572)) ([16529d7](https://github.com/embedded-pro/embedded-infra-lib/commit/16529d773417547c2c08163eedf6fb8ff7035227))
* Add ServiceProxyResponseQueue ([#338](https://github.com/embedded-pro/embedded-infra-lib/issues/338)) ([88cb197](https://github.com/embedded-pro/embedded-infra-lib/commit/88cb197acb2f38d3b6fad00f88983cf15d49c864))
* Add streaming of little endian mac addresses ([#336](https://github.com/embedded-pro/embedded-infra-lib/issues/336)) ([e3d7fd8](https://github.com/embedded-pro/embedded-infra-lib/commit/e3d7fd8f12ad934b98a86a6b27d8f574049f12b3))
* Add targets in order upgrade pack ([#488](https://github.com/embedded-pro/embedded-infra-lib/issues/488)) ([e528794](https://github.com/embedded-pro/embedded-infra-lib/commit/e528794ef639b5884ade70aa79f6048c3a8ccf58))
* Add VT100 terminal emulator as services/terminal ([#112](https://github.com/embedded-pro/embedded-infra-lib/issues/112)) ([8c40b07](https://github.com/embedded-pro/embedded-infra-lib/commit/8c40b074d7d35bfa096993e02191bfabda1c47e6))
* Add WithSharedAccess&lt;T&gt; wrapper ([#114](https://github.com/embedded-pro/embedded-infra-lib/issues/114)) ([69e25bc](https://github.com/embedded-pro/embedded-infra-lib/commit/69e25bc615ffd978e9f48717735415c578e5a2ee))
* Added EcDsa256 bit support for sign and verify ([#651](https://github.com/embedded-pro/embedded-infra-lib/issues/651)) ([bc39360](https://github.com/embedded-pro/embedded-infra-lib/commit/bc39360c56bf232e5ac8a951323e2bacd9f34189))
* Added generic gatt dis characteristic uuid ([#457](https://github.com/embedded-pro/embedded-infra-lib/issues/457)) ([be6fdde](https://github.com/embedded-pro/embedded-infra-lib/commit/be6fddea702f47ef816fe4fc976cdd609c1fbe87))
* Added hal/generic/UartGeneric and hal/generic/SynchronousUartGeneric ([#535](https://github.com/embedded-pro/embedded-infra-lib/issues/535)) ([799e0ee](https://github.com/embedded-pro/embedded-infra-lib/commit/799e0eeae498521471a48724fee54564ecb295d5))
* Added infra::MockFunction helper function for testing callbacks via infra::Function ([#658](https://github.com/embedded-pro/embedded-infra-lib/issues/658)) ([49810ee](https://github.com/embedded-pro/embedded-infra-lib/commit/49810eef4d70e477dc8d96b947263d621fe47bda))
* Added SerialCommunicationLoopback ([#440](https://github.com/embedded-pro/embedded-infra-lib/issues/440)) ([2c87dfb](https://github.com/embedded-pro/embedded-infra-lib/commit/2c87dfb5ecd1e76669af69a97f80c29bfab773b9))
* Ble interface improvements ([#300](https://github.com/embedded-pro/embedded-infra-lib/issues/300)) ([88a4689](https://github.com/embedded-pro/embedded-infra-lib/commit/88a4689e8f08e2afe856170aa5b5036f69d1610c))
* **ble:** Add a volatile BondStorage and report the ATT MTU from the GATT server ([#146](https://github.com/embedded-pro/embedded-infra-lib/issues/146)) ([c7a4d08](https://github.com/embedded-pro/embedded-infra-lib/commit/c7a4d08ee2e69e24e28ebe198bc8a10a6c972f93))
* **ble:** Add raw SetDataLength and SetPhy, and a decorator that drives them ([#136](https://github.com/embedded-pro/embedded-infra-lib/issues/136)) ([99c41b8](https://github.com/embedded-pro/embedded-infra-lib/commit/99c41b8d2a4fc3bb529d21bf0ac3756b1dcb4f68))
* **bootloader:** Add a single-stage bootloader on upgrade/boot_loader ([#187](https://github.com/embedded-pro/embedded-infra-lib/issues/187)) ([7e27f67](https://github.com/embedded-pro/embedded-infra-lib/commit/7e27f675db6a2b549cd8c7e4c7a80c3f049a1372))
* **bootloader:** Bootloader_image host tool, key slot and native host-tool builds ([#189](https://github.com/embedded-pro/embedded-infra-lib/issues/189)) ([6939952](https://github.com/embedded-pro/embedded-infra-lib/commit/693995214c4da8b0ea87095501b5846ad52d2921))
* **bootloader:** Inject-keys writes the key slot into a built bootloader ([#190](https://github.com/embedded-pro/embedded-infra-lib/issues/190)) ([7d1b78b](https://github.com/embedded-pro/embedded-infra-lib/commit/7d1b78bd6c33f71243f1f88aac326a419bc1a1c0))
* **bootloader:** Pack builds a signed upgrade pack; an emulated flash and image layout ([#191](https://github.com/embedded-pro/embedded-infra-lib/issues/191)) ([d04a3b3](https://github.com/embedded-pro/embedded-infra-lib/commit/d04a3b34f55c0b979a8e2cced310225a5dee10a4))
* Changed compile definitions to be compatible with the gnu assembler ([#554](https://github.com/embedded-pro/embedded-infra-lib/issues/554)) ([5a5e5dc](https://github.com/embedded-pro/embedded-infra-lib/commit/5a5e5dca2cc522875b13f8a8ceebc73037dc0c94))
* Changed EMIL_ENABLE_GLOBAL_TRACING define to EMIL_ENABLE_TRACING and EMIL_DISABLE_TRACING ([#521](https://github.com/embedded-pro/embedded-infra-lib/issues/521)) ([2d4eb48](https://github.com/embedded-pro/embedded-infra-lib/commit/2d4eb489817fc36b35ff758bf4d9acbc3e7ceda5))
* **cmake:** Add emil_enable_warnings ([#195](https://github.com/embedded-pro/embedded-infra-lib/issues/195)) ([6453813](https://github.com/embedded-pro/embedded-infra-lib/commit/6453813f1d34b4c15350cef6853cc25670ec06cd))
* **cmake:** Drop function names from assert() strings on arm-none-eabi ([#208](https://github.com/embedded-pro/embedded-infra-lib/issues/208)) ([65484c8](https://github.com/embedded-pro/embedded-infra-lib/commit/65484c84ef23e7fafd622f2c04cd052359e7bf0d))
* Crc with automatic table generation ([#636](https://github.com/embedded-pro/embedded-infra-lib/issues/636)) ([23ac162](https://github.com/embedded-pro/embedded-infra-lib/commit/23ac162fbd3be451bd0b6a3d4488e6c8b9d38b1b))
* Dd elliptic curve ([#14](https://github.com/embedded-pro/embedded-infra-lib/issues/14)) ([71e59b8](https://github.com/embedded-pro/embedded-infra-lib/commit/71e59b877a4e18de0294ff1fd4b289ca0dc43f03))
* Disabled documentation warning when compiling with AppleClang ([#618](https://github.com/embedded-pro/embedded-infra-lib/issues/618)) ([5fd230a](https://github.com/embedded-pro/embedded-infra-lib/commit/5fd230aa0c71787108fa7320dddc3478eee8b2ac))
* **drivers:** Add a 24xx01 to 24xx16 serial EEPROM driver ([#183](https://github.com/embedded-pro/embedded-infra-lib/issues/183)) ([d11de26](https://github.com/embedded-pro/embedded-infra-lib/commit/d11de26f27fa99670a85afa45a407c06d4a07082))
* **drivers:** Add a CS43L22 audio output driver ([#165](https://github.com/embedded-pro/embedded-infra-lib/issues/165)) ([3f604e6](https://github.com/embedded-pro/embedded-infra-lib/commit/3f604e66542d37edc46b55f6a27250f0f743af17))
* **drivers:** Add a generic mipi dsi display driver ([#161](https://github.com/embedded-pro/embedded-infra-lib/issues/161)) ([8d4f922](https://github.com/embedded-pro/embedded-infra-lib/commit/8d4f922941f9e06453fb41b2cd914414c1245a50))
* **drivers:** Add an MP34DT05 microphone driver ([#159](https://github.com/embedded-pro/embedded-infra-lib/issues/159)) ([bb30631](https://github.com/embedded-pro/embedded-infra-lib/commit/bb306319f53b9a55105d82db7c0b0a8dcea8940f))
* **drivers:** Add an MP45DT02 microphone driver and share the PDM microphone logic ([#167](https://github.com/embedded-pro/embedded-infra-lib/issues/167)) ([f6a49d5](https://github.com/embedded-pro/embedded-infra-lib/commit/f6a49d53f746e36764bfd56778ea0510378b33a6))
* **drivers:** Add lis302dl, lis3dsh and iis2dlpc accelerometer drivers ([#169](https://github.com/embedded-pro/embedded-infra-lib/issues/169)) ([20c0cd7](https://github.com/embedded-pro/embedded-infra-lib/commit/20c0cd71ba42bf94c2d343fba91c257e7999960a))
* **drivers:** Add the FT6x06 touch screen controller driver ([#172](https://github.com/embedded-pro/embedded-infra-lib/issues/172)) ([332084f](https://github.com/embedded-pro/embedded-infra-lib/commit/332084f156705a58c97c55d54d28f49b9270534b))
* **drivers:** Verify DRV8711 configuration by read-back, fix RESET polarity ([#144](https://github.com/embedded-pro/embedded-infra-lib/issues/144)) ([d9e64d8](https://github.com/embedded-pro/embedded-infra-lib/commit/d9e64d878f16524d0178e050963b32b42e9abc1a))
* Extend gpio interrupt interface to enable immediate interrupt handlers ([#721](https://github.com/embedded-pro/embedded-infra-lib/issues/721)) ([95ddf85](https://github.com/embedded-pro/embedded-infra-lib/commit/95ddf856192b8eb7e7282f3cb6f4e028aef200ad))
* Flash sfdp autodiscovery ([#94](https://github.com/embedded-pro/embedded-infra-lib/issues/94)) ([321a369](https://github.com/embedded-pro/embedded-infra-lib/commit/321a369d9ef75a41b212c38578aba774bd47bfb0))
* Forward tags to scenario request handler ([#483](https://github.com/embedded-pro/embedded-infra-lib/issues/483)) ([a66f711](https://github.com/embedded-pro/embedded-infra-lib/commit/a66f711cd582fa099fe92db0d4995d2f052aba19))
* **fsm:** Flash-resident table, entered hooks, mapped completions and handled-event tracing ([#141](https://github.com/embedded-pro/embedded-infra-lib/issues/141)) ([28ee6de](https://github.com/embedded-pro/embedded-infra-lib/commit/28ee6de4ab3cc50603d8d782ddde27fbe2506f85))
* Gap proto extension before sesame ([#688](https://github.com/embedded-pro/embedded-infra-lib/issues/688)) ([d5efa72](https://github.com/embedded-pro/embedded-infra-lib/commit/d5efa729fd51f7c734e6ee751eb255f4acfc8246))
* Generate string literals ([#699](https://github.com/embedded-pro/embedded-infra-lib/issues/699)) ([d272b1f](https://github.com/embedded-pro/embedded-infra-lib/commit/d272b1f8774435755ecb8e0e51f8a1873612b692))
* Generic pairing/bonding classes updated ([#330](https://github.com/embedded-pro/embedded-infra-lib/issues/330)) ([dbda405](https://github.com/embedded-pro/embedded-infra-lib/commit/dbda405cc2ef2d356fbe707df5389042a49c7959))
* Hal qemu ([#90](https://github.com/embedded-pro/embedded-infra-lib/issues/90)) ([9c3d4c3](https://github.com/embedded-pro/embedded-infra-lib/commit/9c3d4c32bba0123abdc0013b8b9d5aea26e1f103))
* **hal/null:** Add null peripheral implementations ([#206](https://github.com/embedded-pro/embedded-infra-lib/issues/206)) ([c6e9c22](https://github.com/embedded-pro/embedded-infra-lib/commit/c6e9c221aaa8190607ccdbd6f751fb7551ce8b21))
* **hal/qemu:** Add CMSDK timer, cycle counter and line UART ([#207](https://github.com/embedded-pro/embedded-infra-lib/issues/207)) ([5940418](https://github.com/embedded-pro/embedded-infra-lib/commit/594041879bd40e9a4d9de9961dc4784b0dd668ea))
* **hal/qemu:** Add semihosting-backed file, flash and EEPROM ([#205](https://github.com/embedded-pro/embedded-infra-lib/issues/205)) ([bb8685e](https://github.com/embedded-pro/embedded-infra-lib/commit/bb8685ea0da3af102a4b7308415d455ab1c50f51))
* **hal:** Add a camera interface and OmniVision sensor building blocks ([#164](https://github.com/embedded-pro/embedded-infra-lib/issues/164)) ([34d9cd1](https://github.com/embedded-pro/embedded-infra-lib/commit/34d9cd1f5fd2e1f67e935b7ff931873bc8728e04))
* **hal:** Add audio input and output interfaces ([#157](https://github.com/embedded-pro/embedded-infra-lib/issues/157)) ([d954dc5](https://github.com/embedded-pro/embedded-infra-lib/commit/d954dc54f56700d413e67db42aff9dfdc0e8b0da))
* **hal:** Add block device interface ([#156](https://github.com/embedded-pro/embedded-infra-lib/issues/156)) ([5605a17](https://github.com/embedded-pro/embedded-infra-lib/commit/5605a17b6e5eeb99641a52bac63a3ca303983eaf))
* **hal:** Add flush to the block device interface ([#174](https://github.com/embedded-pro/embedded-infra-lib/issues/174)) ([4eda84e](https://github.com/embedded-pro/embedded-infra-lib/commit/4eda84e0cf56309e7e4794cb8ed2164910d40e8a))
* **hal:** Add hal::cortex::JumpToApplication ([#188](https://github.com/embedded-pro/embedded-infra-lib/issues/188)) ([fea9b96](https://github.com/embedded-pro/embedded-infra-lib/commit/fea9b963a93430f94d15449246a9907b8f93af0f))
* **hal:** Add watchdog and low-power interfaces, and an event dispatcher with watchdog supervision ([#149](https://github.com/embedded-pro/embedded-infra-lib/issues/149)) ([501b20e](https://github.com/embedded-pro/embedded-infra-lib/commit/501b20e42efc14d6338239ddbf48d6a3ced0d34e))
* **hal:** Query whether a Cortex-M interrupt is pending ([#193](https://github.com/embedded-pro/embedded-infra-lib/issues/193)) ([063c64f](https://github.com/embedded-pro/embedded-infra-lib/commit/063c64ff190e26928f0ad901fe068fbd5c4c78a5))
* **hal:** Take PWM duty cycles as a Q16 hal::DutyCycle ([#142](https://github.com/embedded-pro/embedded-infra-lib/issues/142)) ([93f6584](https://github.com/embedded-pro/embedded-infra-lib/commit/93f6584193046901f7c0534c88489d21088d516a))
* HttpClientBasic will now reset the contentError flag before a new connection is attempted ([#598](https://github.com/embedded-pro/embedded-infra-lib/issues/598)) ([c0e6755](https://github.com/embedded-pro/embedded-infra-lib/commit/c0e67552bc328b1947f44ed0370cea6820c0512d))
* Implement persisted mbed tls session ([#602](https://github.com/embedded-pro/embedded-infra-lib/issues/602)) ([53d45ce](https://github.com/embedded-pro/embedded-infra-lib/commit/53d45ce8006c6a6e504ee90266feaa8b3ad235bc))
* **infra/util:** Add ExecutionTimeStatistics ([#204](https://github.com/embedded-pro/embedded-infra-lib/issues/204)) ([cfa969e](https://github.com/embedded-pro/embedded-infra-lib/commit/cfa969e013b81ab92535a109a0faa2220344785b))
* **infra/util:** Add TripleBuffer ([#196](https://github.com/embedded-pro/embedded-infra-lib/issues/196)) ([1e4405a](https://github.com/embedded-pro/embedded-infra-lib/commit/1e4405a27025242e19df4c127937c3fcd52e2d74))
* Made EventDispatcher and EventDispatcherWithWeakptr exception safe when executing an action ([#525](https://github.com/embedded-pro/embedded-infra-lib/issues/525)) ([46a118c](https://github.com/embedded-pro/embedded-infra-lib/commit/46a118c9d792981f282abcf8bb980bc754aa152b))
* Move the GATT client to a per-connection architecture ([#118](https://github.com/embedded-pro/embedded-infra-lib/issues/118)) ([5ff138b](https://github.com/embedded-pro/embedded-infra-lib/commit/5ff138b61b5cba86f5500f649fb712ebb4acaaca))
* Optional tracing ([#489](https://github.com/embedded-pro/embedded-infra-lib/issues/489)) ([0c594d9](https://github.com/embedded-pro/embedded-infra-lib/commit/0c594d954fa1e5d9458d0dbbbd8f186da735793a))
* Promote all qemu/cortex components to cortex_m ([#104](https://github.com/embedded-pro/embedded-infra-lib/issues/104)) ([b2ac7ed](https://github.com/embedded-pro/embedded-infra-lib/commit/b2ac7ed7f6121f9aa1b1e15a68986af0cfca63de))
* Protobuf: add support for optional keyword ([#661](https://github.com/embedded-pro/embedded-infra-lib/issues/661)) ([82032aa](https://github.com/embedded-pro/embedded-infra-lib/commit/82032aaeceed20d8b5fd588456e9b600da7a8263))
* Protobuf: add support for optional keyword ([#665](https://github.com/embedded-pro/embedded-infra-lib/issues/665)) ([b33ed06](https://github.com/embedded-pro/embedded-infra-lib/commit/b33ed0647d149cb6af81bcbe9daeeb6c4c6e92ab))
* Quad SPI flashes above 16 MB in their power-up mode, SFDP parsed as JESD216, RK043FN48H panel timing, I2C scanner ([#173](https://github.com/embedded-pro/embedded-infra-lib/issues/173)) ([afc420f](https://github.com/embedded-pro/embedded-infra-lib/commit/afc420fa378597a3d215e1b02e905ec344dfc9e7))
* Refactor adc to support multiple samples ([#530](https://github.com/embedded-pro/embedded-infra-lib/issues/530)) ([419f636](https://github.com/embedded-pro/embedded-infra-lib/commit/419f636bd76f2c0ee2f7524ca548e724bf479e27))
* Removed Dac.hpp ([#439](https://github.com/embedded-pro/embedded-infra-lib/issues/439)) ([4b52156](https://github.com/embedded-pro/embedded-infra-lib/commit/4b5215609b9ee2a6ca72d8d660b8c797aa3e31c9))
* Services/network/HttpClientBasic is now able to process more than 1 request ([#576](https://github.com/embedded-pro/embedded-infra-lib/issues/576)) ([0df2625](https://github.com/embedded-pro/embedded-infra-lib/commit/0df26250e0e0894e7a3bb9af2d0306aa4d6cc312))
* **services/peripheral:** Add LedPattern and LedPatternPlayer ([#201](https://github.com/embedded-pro/embedded-infra-lib/issues/201)) ([a9f1e17](https://github.com/embedded-pro/embedded-infra-lib/commit/a9f1e1729fdbae4f96925df8a96995d25e1883b4))
* **services/util:** Add IsDecimalToken and ParseDecimal ([#197](https://github.com/embedded-pro/embedded-infra-lib/issues/197)) ([fdec7a1](https://github.com/embedded-pro/embedded-infra-lib/commit/fdec7a17b78e893916ee62c80034f13872d9441f))
* **services/util:** Add NvmRecordStore ([#214](https://github.com/embedded-pro/embedded-infra-lib/issues/214)) ([6c49fff](https://github.com/embedded-pro/embedded-infra-lib/commit/6c49fffe20562301081dc86b1830f3d0d967f1c4))
* **services/util:** Add NvmRegion, NvmEepromRegion and NvmImage ([#199](https://github.com/embedded-pro/embedded-infra-lib/issues/199)) ([36021e7](https://github.com/embedded-pro/embedded-infra-lib/commit/36021e732ce442679f38c97cea54a0ab7b239812))
* **services/util:** Add SerialCommunicationMirror ([#198](https://github.com/embedded-pro/embedded-infra-lib/issues/198)) ([1956825](https://github.com/embedded-pro/embedded-infra-lib/commit/1956825cf33083156061787a89daad6fa3164f4e))
* **services:** Add a software SHA-256 and a persistent BondStorage ([#148](https://github.com/embedded-pro/embedded-infra-lib/issues/148)) ([f505e02](https://github.com/embedded-pro/embedded-infra-lib/commit/f505e0201ed4413982e15924839d1b1b122fa666))
* **services:** Add hil terminal services for hardware-in-the-loop validation ([#152](https://github.com/embedded-pro/embedded-infra-lib/issues/152)) ([dd77048](https://github.com/embedded-pro/embedded-infra-lib/commit/dd770481d6d8355f89d21ceb5d248e53335bcad7))
* Sesame stack which does not execute in interrupt context ([#514](https://github.com/embedded-pro/embedded-infra-lib/issues/514)) ([4dc5736](https://github.com/embedded-pro/embedded-infra-lib/commit/4dc5736b2814734a66a1de75d2eabb356d1ed6ff))
* Split GAP into central and peripheral roles with asynchronous, status returning operations ([#117](https://github.com/embedded-pro/embedded-infra-lib/issues/117)) ([2cb78cd](https://github.com/embedded-pro/embedded-infra-lib/commit/2cb78cdbff6a3968bfd418812d0da9aa7b07f4e0))
* Support 16-bit register addresses in register bus access and I2C ([#160](https://github.com/embedded-pro/embedded-infra-lib/issues/160)) ([34a919f](https://github.com/embedded-pro/embedded-infra-lib/commit/34a919fd2ad2f6da18048089745bf4a621a91762))
* Support payloads bigger than the MaxSendStreamSize ([#331](https://github.com/embedded-pro/embedded-infra-lib/issues/331)) ([c411f66](https://github.com/embedded-pro/embedded-infra-lib/commit/c411f66f7ae972786a7fa1134989ab8e4f0631aa))
* Support streaming echo messages ([#435](https://github.com/embedded-pro/embedded-infra-lib/issues/435)) ([07756bb](https://github.com/embedded-pro/embedded-infra-lib/commit/07756bb41f068adbf3a2eb76adb2778fff5491f0))
* Update usb interface ([2b9fcb7](https://github.com/embedded-pro/embedded-infra-lib/commit/2b9fcb7b3e385669141604776217268741b8e876))
* Update usb interface ([a955fab](https://github.com/embedded-pro/embedded-infra-lib/commit/a955fab6f32ef020f853de01d118cf3934208ce6))
* Update usb interface ([d0d47dc](https://github.com/embedded-pro/embedded-infra-lib/commit/d0d47dc608aba2cd3f2e2931df1f60e57d455760))
* Update usb interface ([e82c7d0](https://github.com/embedded-pro/embedded-infra-lib/commit/e82c7d0bbcb976325a985119575eab0c2a912136))
* **upgrade/staging:** Stage and check an upgrade pack from the application ([#200](https://github.com/embedded-pro/embedded-infra-lib/issues/200)) ([acab038](https://github.com/embedded-pro/embedded-infra-lib/commit/acab0386afaf9cf1c1899d78132ec3864e20a057))
* **upgrade:** Build the boot loader without ECHO or mbedTLS ([#186](https://github.com/embedded-pro/embedded-infra-lib/issues/186)) ([8e0cab9](https://github.com/embedded-pro/embedded-infra-lib/commit/8e0cab9f3a733ab2fe5dc7df92effd95020bd056))
* **upgrade:** The pack builder signs and encrypts without mbedTLS ([#192](https://github.com/embedded-pro/embedded-infra-lib/issues/192)) ([2ab5289](https://github.com/embedded-pro/embedded-infra-lib/commit/2ab5289f908b2f385bf7c86f8fe8d302eb777e84))
* Usb host ([2bf858e](https://github.com/embedded-pro/embedded-infra-lib/commit/2bf858e41315fa26417c172d4fcaf39ea2c3c12e))
* Usb host ([d928d0a](https://github.com/embedded-pro/embedded-infra-lib/commit/d928d0a4e354fbe035b981de3f9082c007a5ddd5))
* **util:** Add crcs with small tables and shrink infra::Function and table state machines ([#178](https://github.com/embedded-pro/embedded-infra-lib/issues/178)) ([76f37cc](https://github.com/embedded-pro/embedded-infra-lib/commit/76f37cc6304cd33954cd941a1021e08286c93fd3))
* **util:** Add HotSwapFunction for replacing a callable that an interrupt keeps invoking ([#179](https://github.com/embedded-pro/embedded-infra-lib/issues/179)) ([2b7c9f6](https://github.com/embedded-pro/embedded-infra-lib/commit/2b7c9f6c1ce1062c7bb9a4a22c8a5bde46a62b4d))


### Bug Fixes

* Accept the address past the last sector in FlashHomogeneous and FlashHeterogeneous ([#222](https://github.com/embedded-pro/embedded-infra-lib/issues/222)) ([2e2a3ba](https://github.com/embedded-pro/embedded-infra-lib/commit/2e2a3ba06deb910efb8ab6d2c87cad14db3550a3))
* Add acd sources to lwip ([#400](https://github.com/embedded-pro/embedded-infra-lib/issues/400)) ([a4f68ef](https://github.com/embedded-pro/embedded-infra-lib/commit/a4f68efdf19e7b556cb6fe2cba0165908f56be8c))
* Add LR diagnostic to abort() and remove C-style formatting ([#113](https://github.com/embedded-pro/embedded-infra-lib/issues/113)) ([18bc81f](https://github.com/embedded-pro/embedded-infra-lib/commit/18bc81f5a0e50126a5434e69ee04a35425b30769))
* Added workaround mbedtls and clang-cl incomatibility ([#441](https://github.com/embedded-pro/embedded-infra-lib/issues/441)) ([063b595](https://github.com/embedded-pro/embedded-infra-lib/commit/063b59508f1d09c2675b338c7b54d64934f7792c))
* Avoid overflow when scheduling TimerSingleShot ([#612](https://github.com/embedded-pro/embedded-infra-lib/issues/612)) ([ea4683c](https://github.com/embedded-pro/embedded-infra-lib/commit/ea4683c464a2272936995bc89a9ff9bed506d1a7))
* Backport upstream bug fixes from amp-embedded-infra-lib ([#105](https://github.com/embedded-pro/embedded-infra-lib/issues/105)) ([8cd6166](https://github.com/embedded-pro/embedded-infra-lib/commit/8cd6166b45ad7671a5a41feacf7a8cb0b771d630))
* Ble advertisement parser erroneous data handling ([#600](https://github.com/embedded-pro/embedded-infra-lib/issues/600)) ([f6d6b5e](https://github.com/embedded-pro/embedded-infra-lib/commit/f6d6b5efb7ee6bad5d13079310d40280803586c7))
* **ble:** Align GAP and GATT with the Bluetooth Core Specification ([#132](https://github.com/embedded-pro/embedded-infra-lib/issues/132)) ([8e92649](https://github.com/embedded-pro/embedded-infra-lib/commit/8e9264961582ad630418b37fcf6a49e606676414))
* **bootloader:** Keep the status journal across power loss ([#216](https://github.com/embedded-pro/embedded-infra-lib/issues/216)) ([36487e8](https://github.com/embedded-pro/embedded-infra-lib/commit/36487e84a2e4e1792b3c3131353e0ef0ff4a40bb))
* BufferingStreamReader OOB access and Echo segments calculated correctly ([#569](https://github.com/embedded-pro/embedded-infra-lib/issues/569)) ([b1c1d12](https://github.com/embedded-pro/embedded-infra-lib/commit/b1c1d12d8bb3414cfd52b6b295388c472c1f7f12))
* Ccache ([#17](https://github.com/embedded-pro/embedded-infra-lib/issues/17)) ([2834a8c](https://github.com/embedded-pro/embedded-infra-lib/commit/2834a8cd60244125a9237a466a04c7219b5be61d))
* ConnectionMbedTls no longer calls DataReceived() with 0 bytes ([#585](https://github.com/embedded-pro/embedded-infra-lib/issues/585)) ([cd74d66](https://github.com/embedded-pro/embedded-infra-lib/commit/cd74d664717066664cbb99cc7619a7919dffbcac))
* Corrected incorrect destructor syntax ([#460](https://github.com/embedded-pro/embedded-infra-lib/issues/460)) ([e01dd98](https://github.com/embedded-pro/embedded-infra-lib/commit/e01dd985d0d4699dc859d3e8fc375c72dccf8a89))
* **cortex_m:** Unlock the data watchpoint and trace unit where its software lock is set ([#177](https://github.com/embedded-pro/embedded-infra-lib/issues/177)) ([77baabe](https://github.com/embedded-pro/embedded-infra-lib/commit/77baabed4e1642bdde233ceff27b9166fea055c0))
* Cpp:S6232 well-defined type-punning method should be used instead of a union-based one ([d809c17](https://github.com/embedded-pro/embedded-infra-lib/commit/d809c173cacefd3bf2d661718111d5d301a95fc1))
* Destruction of HttpClientJson while resetting the reader resulted in memory corruption ([#404](https://github.com/embedded-pro/embedded-infra-lib/issues/404)) ([ed8a8a0](https://github.com/embedded-pro/embedded-infra-lib/commit/ed8a8a0e5893074fc56fde94cfdb003a870e930c))
* Detaching HttpClient while in HeaderAvailable resulted in a crash ([#406](https://github.com/embedded-pro/embedded-infra-lib/issues/406)) ([a905a30](https://github.com/embedded-pro/embedded-infra-lib/commit/a905a306be194c7cf6380e70cf83b668c8d27425))
* **drivers:** Align the CS43L22 driver with its datasheet and release I2C register completions ([#166](https://github.com/embedded-pro/embedded-infra-lib/issues/166)) ([91d8a95](https://github.com/embedded-pro/embedded-infra-lib/commit/91d8a9587b12778452c72adc5dcc3bb6a47a9c42))
* **drivers:** Flush the stmpe811 FIFO when it is started ([#170](https://github.com/embedded-pro/embedded-infra-lib/issues/170)) ([7d8ba3e](https://github.com/embedded-pro/embedded-infra-lib/commit/7d8ba3eefd348182859e20d73ee684dfcc659560))
* **drivers:** Harden imu polling against stop and register sequences ([#171](https://github.com/embedded-pro/embedded-infra-lib/issues/171)) ([fe76c95](https://github.com/embedded-pro/embedded-infra-lib/commit/fe76c954aef8aa6c824a4317d4a52d4ec6053f10))
* Duplicate header guard HAL_UART_HOST_HPP ([#558](https://github.com/embedded-pro/embedded-infra-lib/issues/558)) ([a8b1e63](https://github.com/embedded-pro/embedded-infra-lib/commit/a8b1e639d42718fab274590a38f548ffe02270c0))
* Echo: only ContinueReceiveMessage() when readerPtr != nullptr ([#701](https://github.com/embedded-pro/embedded-infra-lib/issues/701)) ([81c87c4](https://github.com/embedded-pro/embedded-infra-lib/commit/81c87c4926cbdb89830c4003277a1919a26a6cec))
* **echo:** Build native ECHO plugins from the EMIL source tree ([#145](https://github.com/embedded-pro/embedded-infra-lib/issues/145)) ([ac562f9](https://github.com/embedded-pro/embedded-infra-lib/commit/ac562f95ed0fd06b5e5b8a05b0d85205498bfde7))
* **echo:** Fix generation of tracer class for empty services ([#671](https://github.com/embedded-pro/embedded-infra-lib/issues/671)) ([751fefd](https://github.com/embedded-pro/embedded-infra-lib/commit/751fefdd673e364c492efcaa2bf892281f73c396))
* **echo:** Support serializing nested messages ([#670](https://github.com/embedded-pro/embedded-infra-lib/issues/670)) ([63c55e0](https://github.com/embedded-pro/embedded-infra-lib/commit/63c55e048888397a3b163762e919256e4fe1f2da))
* Emil test helpers ([#87](https://github.com/embedded-pro/embedded-infra-lib/issues/87)) ([2848dbf](https://github.com/embedded-pro/embedded-infra-lib/commit/2848dbf163a6ebf159e29f7f4f73b96f7773d20d))
* Enable service scoping of method invocations in services.echo_console ([#325](https://github.com/embedded-pro/embedded-infra-lib/issues/325)) ([7090a40](https://github.com/embedded-pro/embedded-infra-lib/commit/7090a407f50d89073c468381e5207f1c0f56b6c1))
* **hal:** Issue ISB after disabling an external IRQ in the NVIC ([#154](https://github.com/embedded-pro/embedded-infra-lib/issues/154)) ([7392fb0](https://github.com/embedded-pro/embedded-infra-lib/commit/7392fb0f89c6709ad111ad9aecc718e6ba0a2dbf))
* **hal:** Set TimerServiceGeneric quit flag under the mutex to stop a shutdown deadlock ([#218](https://github.com/embedded-pro/embedded-infra-lib/issues/218)) ([b03411e](https://github.com/embedded-pro/embedded-infra-lib/commit/b03411ec8379ed11bcf24aa26a5d4979f6db42eb))
* Handle echo message split over multiple streams ([#481](https://github.com/embedded-pro/embedded-infra-lib/issues/481)) ([37d7878](https://github.com/embedded-pro/embedded-infra-lib/commit/37d7878f709090e9d556e9b84c7bf6eeafa1c6e0))
* Heap memory leak on SerializerFactory::OnHeap ([#561](https://github.com/embedded-pro/embedded-infra-lib/issues/561)) ([0ed606b](https://github.com/embedded-pro/embedded-infra-lib/commit/0ed606bb6fdb925e1511314d4f3b25ab19632a18))
* HttpClientBasic reporting error for reestablished connections ([#473](https://github.com/embedded-pro/embedded-infra-lib/issues/473)) ([0619299](https://github.com/embedded-pro/embedded-infra-lib/commit/0619299fb6330cd7cee92ac952fad229317f64f3))
* Incorrect handling of float numbers in json ([#478](https://github.com/embedded-pro/embedded-infra-lib/issues/478)) ([c8ee456](https://github.com/embedded-pro/embedded-infra-lib/commit/c8ee456e6936a76a1e7cc3ab18198b7def9d2834))
* Infra/util/Endian: fix comparison against C++ version ([#486](https://github.com/embedded-pro/embedded-infra-lib/issues/486)) ([4fe74e5](https://github.com/embedded-pro/embedded-infra-lib/commit/4fe74e5751c90eca2786d263cbf6bca1520a4aba))
* Networking on linux ([#594](https://github.com/embedded-pro/embedded-infra-lib/issues/594)) ([972ff81](https://github.com/embedded-pro/embedded-infra-lib/commit/972ff816320440f3ee837d14c50b8c8aa6a516d6))
* Null json value ([#470](https://github.com/embedded-pro/embedded-infra-lib/issues/470)) ([e72d48f](https://github.com/embedded-pro/embedded-infra-lib/commit/e72d48fd105cd8b9fd2cfe5d780a91e4591f89bd))
* Pad 0xff when add hex and elf to upgrade pack ([#646](https://github.com/embedded-pro/embedded-infra-lib/issues/646)) ([5c5d318](https://github.com/embedded-pro/embedded-infra-lib/commit/5c5d3186c45e3463d57535a1d07cf011da91f6dc))
* RAII for SystemTickTimerService and add LowPowerStrategyCortex ([#110](https://github.com/embedded-pro/embedded-infra-lib/issues/110)) ([bce09c3](https://github.com/embedded-pro/embedded-infra-lib/commit/bce09c3931ec821d956be5c62a71db5c264718fb))
* Remove \r from end of line of certificates ([#510](https://github.com/embedded-pro/embedded-infra-lib/issues/510)) ([7f581d8](https://github.com/embedded-pro/embedded-infra-lib/commit/7f581d87f7eab9d0b4635c25886d9b100cac22a3))
* Remove echo dependency from network instantiations ([#63](https://github.com/embedded-pro/embedded-infra-lib/issues/63)) ([74c4ff1](https://github.com/embedded-pro/embedded-infra-lib/commit/74c4ff1b94c34c32af963ff141176b1d207e893d))
* Remove shutdown hazards in UartWindows, echo console and TimerServiceGeneric ([#220](https://github.com/embedded-pro/embedded-infra-lib/issues/220)) ([141f594](https://github.com/embedded-pro/embedded-infra-lib/commit/141f5948fc585bc752554c70eb3d94ba2644a05a))
* Remove virtual destructors reducing binary size ([#502](https://github.com/embedded-pro/embedded-infra-lib/issues/502)) ([fc69a3c](https://github.com/embedded-pro/embedded-infra-lib/commit/fc69a3c85b2a89018d4c9503378737a967912b31))
* Repeated proto message incorrect maxMessageSize calculation ([#617](https://github.com/embedded-pro/embedded-infra-lib/issues/617)) ([2d28a51](https://github.com/embedded-pro/embedded-infra-lib/commit/2d28a51a94ab9f41bd776f16db47ed3ad8335e2c))
* **security_key_generator:** Only define the target on host builds ([#175](https://github.com/embedded-pro/embedded-infra-lib/issues/175)) ([6364c1a](https://github.com/embedded-pro/embedded-infra-lib/commit/6364c1a12112098a009074dfa3b89bd6180b7be6))
* ServiceForwarder with LimitedStreamReader ends up in infinite loop ([#524](https://github.com/embedded-pro/embedded-infra-lib/issues/524)) ([9e7f949](https://github.com/embedded-pro/embedded-infra-lib/commit/9e7f949e96493a2dd4240995b535b3c23d455e51))
* Services.echo_console: parsing tokens of nested messages and arrays, formatting of messages, and properly close upon losing connection ([#712](https://github.com/embedded-pro/embedded-infra-lib/issues/712)) ([4a69845](https://github.com/embedded-pro/embedded-infra-lib/commit/4a69845e0b2ffa44a96b80a792db5a9b44e98742))
* Services/network/ConnectionMbedTls: Hostname() may not be invoked after ConnectionEstablished() ([#609](https://github.com/embedded-pro/embedded-infra-lib/issues/609)) ([fcc469a](https://github.com/embedded-pro/embedded-infra-lib/commit/fcc469aa899cac1fd712016cf8a0c05a89e27637))
* Services/network/WebSocketClientConnectionObserver: Don't close websocket connection after 1 minute ([#578](https://github.com/embedded-pro/embedded-infra-lib/issues/578)) ([d2e0c05](https://github.com/embedded-pro/embedded-infra-lib/commit/d2e0c05d916aeeb88551e42306161ce372bf1aa1))
* **services:** Feed the watchdog in the HIL early-warning callback ([#155](https://github.com/embedded-pro/embedded-infra-lib/issues/155)) ([0059646](https://github.com/embedded-pro/embedded-infra-lib/commit/00596464de0aa4d4ceb0726f2e117e5a85dabf7f))
* Tcp packet fragmentation ([#700](https://github.com/embedded-pro/embedded-infra-lib/issues/700)) ([c419e54](https://github.com/embedded-pro/embedded-infra-lib/commit/c419e5473bdb46fa90bd7282614435f5ab511a10))
* Timer jumped shall trigger next trigger time update ([9bbfb53](https://github.com/embedded-pro/embedded-infra-lib/commit/9bbfb535061a56e76cf9e1aa037269030efff144))
* Timer jumped will trigger next trigger time update ([#590](https://github.com/embedded-pro/embedded-infra-lib/issues/590)) ([9bbfb53](https://github.com/embedded-pro/embedded-infra-lib/commit/9bbfb535061a56e76cf9e1aa037269030efff144))
* Timer limited repeat ([#659](https://github.com/embedded-pro/embedded-infra-lib/issues/659)) ([4f2a49e](https://github.com/embedded-pro/embedded-infra-lib/commit/4f2a49ee501f358965bdb54737f666cf1bafb407))
* Trace outgoing echo calls ([#710](https://github.com/embedded-pro/embedded-infra-lib/issues/710)) ([279bb62](https://github.com/embedded-pro/embedded-infra-lib/commit/279bb6295d1d1c0d7fa9849e6a7ca04805ab84b0))
* UartUnix receiveData callback being called after destruction ([#677](https://github.com/embedded-pro/embedded-infra-lib/issues/677)) ([65f164b](https://github.com/embedded-pro/embedded-infra-lib/commit/65f164b480720379607497f61ad276f35d0474c2))
* UpgradePackBuilderFacade setting mbedtls global memory pool on stack ([#324](https://github.com/embedded-pro/embedded-infra-lib/issues/324)) ([ec567d5](https://github.com/embedded-pro/embedded-infra-lib/commit/ec567d511f40eb3c0962ac4b6ac3479f64c0a871))
* UpgradePackBuilderFacade setting mbedtls global memory pool on stack, causing a crash when combined with ConnectionMbedTls ([ec567d5](https://github.com/embedded-pro/embedded-infra-lib/commit/ec567d511f40eb3c0962ac4b6ac3479f64c0a871))
* Various fixes for echo  ([#462](https://github.com/embedded-pro/embedded-infra-lib/issues/462)) ([0062598](https://github.com/embedded-pro/embedded-infra-lib/commit/006259893b8bd57b7c0796977cd96fc4bfbcc626))


### Performance Improvements

* **hal:** Inline the Cortex-M active and pending interrupt reads and the cycle count ([#194](https://github.com/embedded-pro/embedded-infra-lib/issues/194)) ([46355ed](https://github.com/embedded-pro/embedded-infra-lib/commit/46355ede6ca8f68017f712d33034682a6e17a20b))
* **util:** Invoke HotSwapFunction without a hardware barrier ([#181](https://github.com/embedded-pro/embedded-infra-lib/issues/181)) ([3f8800c](https://github.com/embedded-pro/embedded-infra-lib/commit/3f8800c11bf043ab1374103d7526b49797c4b427))

## [7.2.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v7.1.0...v7.2.0) (2025-04-28)


### Features

* Add address type and rssi to discovered device ([#822](https://github.com/philips-software/amp-embedded-infra-lib/issues/822)) ([2e0b3ec](https://github.com/philips-software/amp-embedded-infra-lib/commit/2e0b3ecac46240163795b4cdac69d48423b8de69))
* Add AreAnyBitsSet() and AreAllBitsSet() ([#823](https://github.com/philips-software/amp-embedded-infra-lib/issues/823)) ([f83c37b](https://github.com/philips-software/amp-embedded-infra-lib/commit/f83c37bb48f733b7e7969d52a0432b98db798113))
* Add ble dtm interface ([#844](https://github.com/philips-software/amp-embedded-infra-lib/issues/844)) ([394cf55](https://github.com/philips-software/amp-embedded-infra-lib/commit/394cf55e9fdc3c1bf104b589ba4824100975dbab))
* Add ble dtm protobuf ([#852](https://github.com/philips-software/amp-embedded-infra-lib/issues/852)) ([587b60a](https://github.com/philips-software/amp-embedded-infra-lib/commit/587b60aafff839b3c7a98165e4cba8e54449cd62))
* Add EchoOnSesameDiffieHellman ([#835](https://github.com/philips-software/amp-embedded-infra-lib/issues/835)) ([384a6a9](https://github.com/philips-software/amp-embedded-infra-lib/commit/384a6a94fc967f432070dbf7b784197acce78fab))
* Add error code to GattClient operations ([#843](https://github.com/philips-software/amp-embedded-infra-lib/issues/843)) ([4b5b4eb](https://github.com/philips-software/amp-embedded-infra-lib/commit/4b5b4eb3adafb1aea164b84b19a7b8b1367fc94e))
* Add NoneAllocated to SharedObjectAllocator ([#808](https://github.com/philips-software/amp-embedded-infra-lib/issues/808)) ([ed9ac24](https://github.com/philips-software/amp-embedded-infra-lib/commit/ed9ac24de4934f103975b71da277d13c28674746))
* Add PulseWidthModulation hal interface ([#834](https://github.com/philips-software/amp-embedded-infra-lib/issues/834)) ([a216de3](https://github.com/philips-software/amp-embedded-infra-lib/commit/a216de39bb3eab10c736a1f62ee734e79658af1d))
* Add sector config for external spi flash ([#848](https://github.com/philips-software/amp-embedded-infra-lib/issues/848)) ([0c71dd6](https://github.com/philips-software/amp-embedded-infra-lib/commit/0c71dd6956464953b9230a5313faf982d77c6f9e))
* Add support to create x509 certificates ([#826](https://github.com/philips-software/amp-embedded-infra-lib/issues/826)) ([7dfa477](https://github.com/philips-software/amp-embedded-infra-lib/commit/7dfa477e696294e13d40253f9e0935cd36f4e06f))
* Add support to resolve MAC address ([#792](https://github.com/philips-software/amp-embedded-infra-lib/issues/792)) ([3b8d1a4](https://github.com/philips-software/amp-embedded-infra-lib/commit/3b8d1a4703a6533d2dbc93322a044839b40da2d1))
* Added configuration to enable tls 1.3  ([#820](https://github.com/philips-software/amp-embedded-infra-lib/issues/820)) ([c392d44](https://github.com/philips-software/amp-embedded-infra-lib/commit/c392d44dcd24318a15f3465e6583a002704f8d63))
* Added GetIntegerAs to JsonObject to convert a JsonValue to a target integer width with bounds checking ([#830](https://github.com/philips-software/amp-embedded-infra-lib/issues/830)) ([c4c26e0](https://github.com/philips-software/amp-embedded-infra-lib/commit/c4c26e05d5b559757824c72830269279dc0e3796))
* Allow stopping AdcMultiChannel measurements ([#859](https://github.com/philips-software/amp-embedded-infra-lib/issues/859)) ([c01515a](https://github.com/philips-software/amp-embedded-infra-lib/commit/c01515ad8f2e05d15c71f8887e8d6c03daea0e2b))
* Documentation update ([#809](https://github.com/philips-software/amp-embedded-infra-lib/issues/809)) ([661a1ee](https://github.com/philips-software/amp-embedded-infra-lib/commit/661a1eeee5cc787f8ab4565c4e7e561bbdaef2a6))
* Streamed http put and post without chunked transfer encoding ([#817](https://github.com/philips-software/amp-embedded-infra-lib/issues/817)) ([1943573](https://github.com/philips-software/amp-embedded-infra-lib/commit/1943573ebc842bba73d8d78cecda11d5dd26e130))
* Update mbedtls from v3.2.1 to v3.6.2 ([#813](https://github.com/philips-software/amp-embedded-infra-lib/issues/813)) ([46b4fe8](https://github.com/philips-software/amp-embedded-infra-lib/commit/46b4fe8c0bc95227959cc5adf0a5f4678c791b98))
* Updated Gap to allow connection param setting and interval change for ble internal flash ([#850](https://github.com/philips-software/amp-embedded-infra-lib/issues/850)) ([72cf794](https://github.com/philips-software/amp-embedded-infra-lib/commit/72cf794a4a253473f39fde91b021f6b394d1bfd5))
* Updated mbedtls config file to latest ([#837](https://github.com/philips-software/amp-embedded-infra-lib/issues/837)) ([dc73dfa](https://github.com/philips-software/amp-embedded-infra-lib/commit/dc73dfaa908a649966cc4c344583c37fbb681042))


### Bug Fixes

* Keep EchoOnConnection alive while the factory is alive ([#840](https://github.com/philips-software/amp-embedded-infra-lib/issues/840)) ([3cdb0c4](https://github.com/philips-software/amp-embedded-infra-lib/commit/3cdb0c458915d17a13c97ce558b875ed1b3eeb9c))
* Keep websocket alive while reader or writer is alive ([#839](https://github.com/philips-software/amp-embedded-infra-lib/issues/839)) ([99efc71](https://github.com/philips-software/amp-embedded-infra-lib/commit/99efc7156a78e39bb18eca263a25d129e0664185))
* Keep websocket alive while reader or writer is alive ([#849](https://github.com/philips-software/amp-embedded-infra-lib/issues/849)) ([ff2743b](https://github.com/philips-software/amp-embedded-infra-lib/commit/ff2743bb3789c48754be58a60db3115fe56b46e4))
* Revert "fix: keep websocket alive while reader or writer is alive ([#839](https://github.com/philips-software/amp-embedded-infra-lib/issues/839))" ([#847](https://github.com/philips-software/amp-embedded-infra-lib/issues/847)) ([eb0fa86](https://github.com/philips-software/amp-embedded-infra-lib/commit/eb0fa86e424b3c2c2735965ca576f681cb920422))
* Services/util/SesameSecured: avoid timing attack on verifying MAC ([#818](https://github.com/philips-software/amp-embedded-infra-lib/issues/818)) ([51dca2d](https://github.com/philips-software/amp-embedded-infra-lib/commit/51dca2dd532975e17cc53e5f43521916ebb2657e))
* Solved crash using uart linux when starting the read thread ([#832](https://github.com/philips-software/amp-embedded-infra-lib/issues/832)) ([a23f00f](https://github.com/philips-software/amp-embedded-infra-lib/commit/a23f00f0ab278d6c6dd7872f5987372f288d5cb0))

## [7.1.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v7.0.0...v7.1.0) (2025-01-15)


### Features

* Add AdcMultiChannel interface ([#784](https://github.com/philips-software/amp-embedded-infra-lib/issues/784)) ([c77731b](https://github.com/philips-software/amp-embedded-infra-lib/commit/c77731ba79bfbe8af22450cf33fcdf4fd30a3587))
* Add ble state 'initiating' ([bcfe895](https://github.com/philips-software/amp-embedded-infra-lib/commit/bcfe895ad4509290a47759763412e638f600a0a6))
* Add instantiations for EchoOnSesameSecured ([#801](https://github.com/philips-software/amp-embedded-infra-lib/issues/801)) ([4c5d083](https://github.com/philips-software/amp-embedded-infra-lib/commit/4c5d083fe29af7a31d9a914e83be7aa5675d8930))
* Add query and fragment parsing to HttpRequestParser ([#766](https://github.com/philips-software/amp-embedded-infra-lib/issues/766)) ([644934b](https://github.com/philips-software/amp-embedded-infra-lib/commit/644934b74cbf7818b76443b4dc6b1cf53a574dc0))
* Add TimerLimitedRepeating::Start overload to support TriggerImmediately ([#760](https://github.com/philips-software/amp-embedded-infra-lib/issues/760)) ([631ec6c](https://github.com/philips-software/amp-embedded-infra-lib/commit/631ec6c217c15b850f4007e55457c71939571b93))
* Add verb and target to HttpClientAuthentication to enable Digest authentication ([#768](https://github.com/philips-software/amp-embedded-infra-lib/issues/768)) ([ea7de38](https://github.com/philips-software/amp-embedded-infra-lib/commit/ea7de38a0830e585dd481779b308b3812179d49a))
* Added starts_with ends_with and ""_s literal for Bounded(Const)String ([#777](https://github.com/philips-software/amp-embedded-infra-lib/issues/777)) ([6c5cb00](https://github.com/philips-software/amp-embedded-infra-lib/commit/6c5cb009407dbc58b7d3727e65930cfd3c40f76c))
* Changed `BoundedString::copy` to copy up to `length-pos` characters ([#779](https://github.com/philips-software/amp-embedded-infra-lib/issues/779)) ([6659905](https://github.com/philips-software/amp-embedded-infra-lib/commit/665990562db32570e9386168fbb9cea48f5e86dd))
* Extend GattClient interface with enable/disable indication/notification ([#744](https://github.com/philips-software/amp-embedded-infra-lib/issues/744)) ([e110c4d](https://github.com/philips-software/amp-embedded-infra-lib/commit/e110c4d31115e2ae14e91bbc40f9cf0f4fa3cb7c))
* Improve hal::Can::Id ([#786](https://github.com/philips-software/amp-embedded-infra-lib/issues/786)) ([50860b1](https://github.com/philips-software/amp-embedded-infra-lib/commit/50860b19f357ababa90d056d3d7cd67f6b7e0ac7))
* Infra::Optional returns the type on Emplace instead of void ([#762](https://github.com/philips-software/amp-embedded-infra-lib/issues/762)) ([49bce7d](https://github.com/philips-software/amp-embedded-infra-lib/commit/49bce7d56bdd656a8c50f5835dab2ae509838c67))
* Make all hal::Can::Id functions constexpr and add static assert tests ([#803](https://github.com/philips-software/amp-embedded-infra-lib/issues/803)) ([6184a66](https://github.com/philips-software/amp-embedded-infra-lib/commit/6184a66a231354c7e5b1b3ef2fa8fd6e479d5a68))
* Make terminal's hardcoded sizes configurable ([#798](https://github.com/philips-software/amp-embedded-infra-lib/issues/798)) ([9cc6606](https://github.com/philips-software/amp-embedded-infra-lib/commit/9cc66069a0ed7c9f2ed582234658459040bf5bec))
* Refactor BodyReader handling in HttpClient implementations ([#781](https://github.com/philips-software/amp-embedded-infra-lib/issues/781)) ([6c84af5](https://github.com/philips-software/amp-embedded-infra-lib/commit/6c84af5324c79219059d1066cc5ce3aad8f2b927))
* Replaced assert with really_assert to align `BoundedString` overflow behaviour with other `Bounded` classes ([#780](https://github.com/philips-software/amp-embedded-infra-lib/issues/780)) ([d3b1218](https://github.com/philips-software/amp-embedded-infra-lib/commit/d3b12180e6ff6082911d857f68454c505458c10a))


### Bug Fixes

* Assert when serial server and terminal receive data queue is full ([#802](https://github.com/philips-software/amp-embedded-infra-lib/issues/802)) ([8a83678](https://github.com/philips-software/amp-embedded-infra-lib/commit/8a83678d41cc1dcf956e328ac893865688765021))
* In HttpClientApplication don't crash when detaching during StatusAvailable ([#770](https://github.com/philips-software/amp-embedded-infra-lib/issues/770)) ([e626133](https://github.com/philips-software/amp-embedded-infra-lib/commit/e626133f463b6df2630be14d50df2a4b9c232bf2))
* When opening an ECHO connection over websockets, use the full URL ([#799](https://github.com/philips-software/amp-embedded-infra-lib/issues/799)) ([4f62987](https://github.com/philips-software/amp-embedded-infra-lib/commit/4f62987aaa129baf88bbd39f2137120fec5f0e89))
* Workaround lwip dhcp+auto-ip issue ([#753](https://github.com/philips-software/amp-embedded-infra-lib/issues/753)) ([2bb0caf](https://github.com/philips-software/amp-embedded-infra-lib/commit/2bb0cafbfec225fcf9fff8d564de65d75bbda55a))

## [7.0.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v6.1.0...v7.0.0) (2024-10-24)


### ⚠ BREAKING CHANGES

* sesame stack which does not execute in interrupt context ([#514](https://github.com/philips-software/amp-embedded-infra-lib/issues/514))

### Features

* Add 256bit ecdsa key support for upgrade pack builder ([#657](https://github.com/philips-software/amp-embedded-infra-lib/issues/657)) ([a72b4d4](https://github.com/philips-software/amp-embedded-infra-lib/commit/a72b4d4a85df0a207675c64a09c630d59a26b20c))
* Add custom clang-format file support ([#668](https://github.com/philips-software/amp-embedded-infra-lib/issues/668)) ([3653875](https://github.com/philips-software/amp-embedded-infra-lib/commit/3653875fa54af2f6c5f610e07177a044821c3b86))
* Add NewConnectionStrategy to SingleConnectionListener ([#747](https://github.com/philips-software/amp-embedded-infra-lib/issues/747)) ([66e4f4a](https://github.com/philips-software/amp-embedded-infra-lib/commit/66e4f4ad7b6b5171c710bea647223db5f7b85f08))
* Add NotifyingSharedOptional::OnAllocatable overload ([#667](https://github.com/philips-software/amp-embedded-infra-lib/issues/667)) ([cb37f67](https://github.com/philips-software/amp-embedded-infra-lib/commit/cb37f67e787ef608dfe7f60aa5df67b05aa71508))
* Add osal/threadx/EventDispatcherThreadX ([#637](https://github.com/philips-software/amp-embedded-infra-lib/issues/637)) ([8c66ddd](https://github.com/philips-software/amp-embedded-infra-lib/commit/8c66dddb6d6efa5d25d097f5c7ffbc74b8362dc9))
* Add selection of TCP echo port to echo_console ([#748](https://github.com/philips-software/amp-embedded-infra-lib/issues/748)) ([3d2622f](https://github.com/philips-software/amp-embedded-infra-lib/commit/3d2622f3674a7d390fdda98fe33852e22cb21f7d))
* Added EcDsa256 bit support for sign and verify ([#651](https://github.com/philips-software/amp-embedded-infra-lib/issues/651)) ([bc39360](https://github.com/philips-software/amp-embedded-infra-lib/commit/bc39360c56bf232e5ac8a951323e2bacd9f34189))
* Added infra::MockFunction helper function for testing callbacks via infra::Function ([#658](https://github.com/philips-software/amp-embedded-infra-lib/issues/658)) ([49810ee](https://github.com/philips-software/amp-embedded-infra-lib/commit/49810eef4d70e477dc8d96b947263d621fe47bda))
* Crc with automatic table generation ([#636](https://github.com/philips-software/amp-embedded-infra-lib/issues/636)) ([23ac162](https://github.com/philips-software/amp-embedded-infra-lib/commit/23ac162fbd3be451bd0b6a3d4488e6c8b9d38b1b))
* Enable SHA384 and SHA512 on mbedtls ([#745](https://github.com/philips-software/amp-embedded-infra-lib/issues/745)) ([2c0351e](https://github.com/philips-software/amp-embedded-infra-lib/commit/2c0351e4c5ce4f212ed1179ee53d52f555c1a13d))
* Extend gpio interrupt interface to enable immediate interrupt handlers ([#721](https://github.com/philips-software/amp-embedded-infra-lib/issues/721)) ([95ddf85](https://github.com/philips-software/amp-embedded-infra-lib/commit/95ddf856192b8eb7e7282f3cb6f4e028aef200ad))
* Gap proto extension before sesame ([#688](https://github.com/philips-software/amp-embedded-infra-lib/issues/688)) ([d5efa72](https://github.com/philips-software/amp-embedded-infra-lib/commit/d5efa729fd51f7c734e6ee751eb255f4acfc8246))
* Generate string literals ([#699](https://github.com/philips-software/amp-embedded-infra-lib/issues/699)) ([d272b1f](https://github.com/philips-software/amp-embedded-infra-lib/commit/d272b1f8774435755ecb8e0e51f8a1873612b692))
* HttpClientBasic will now reset the contentError flag before a new connection is attempted ([#598](https://github.com/philips-software/amp-embedded-infra-lib/issues/598)) ([c0e6755](https://github.com/philips-software/amp-embedded-infra-lib/commit/c0e67552bc328b1947f44ed0370cea6820c0512d))
* Implement persisted mbed tls session ([#602](https://github.com/philips-software/amp-embedded-infra-lib/issues/602)) ([53d45ce](https://github.com/philips-software/amp-embedded-infra-lib/commit/53d45ce8006c6a6e504ee90266feaa8b3ad235bc))
* Make I2cAddress constexpr ([#740](https://github.com/philips-software/amp-embedded-infra-lib/issues/740)) ([ca31705](https://github.com/philips-software/amp-embedded-infra-lib/commit/ca31705a21937ceb07a654d8828eb8f982f468e1))
* Protobuf: add support for optional keyword ([#661](https://github.com/philips-software/amp-embedded-infra-lib/issues/661)) ([82032aa](https://github.com/philips-software/amp-embedded-infra-lib/commit/82032aaeceed20d8b5fd588456e9b600da7a8263))
* Protobuf: add support for optional keyword ([#665](https://github.com/philips-software/amp-embedded-infra-lib/issues/665)) ([b33ed06](https://github.com/philips-software/amp-embedded-infra-lib/commit/b33ed0647d149cb6af81bcbe9daeeb6c4c6e92ab))
* Sesame stack which does not execute in interrupt context ([#514](https://github.com/philips-software/amp-embedded-infra-lib/issues/514)) ([4dc5736](https://github.com/philips-software/amp-embedded-infra-lib/commit/4dc5736b2814734a66a1de75d2eabb356d1ed6ff))


### Bug Fixes

* Echo: only ContinueReceiveMessage() when readerPtr != nullptr ([#701](https://github.com/philips-software/amp-embedded-infra-lib/issues/701)) ([81c87c4](https://github.com/philips-software/amp-embedded-infra-lib/commit/81c87c4926cbdb89830c4003277a1919a26a6cec))
* **echo:** Fix generation of tracer class for empty services ([#671](https://github.com/philips-software/amp-embedded-infra-lib/issues/671)) ([751fefd](https://github.com/philips-software/amp-embedded-infra-lib/commit/751fefdd673e364c492efcaa2bf892281f73c396))
* **echo:** Support serializing nested messages ([#670](https://github.com/philips-software/amp-embedded-infra-lib/issues/670)) ([63c55e0](https://github.com/philips-software/amp-embedded-infra-lib/commit/63c55e048888397a3b163762e919256e4fe1f2da))
* Fix move construct and move assign for Variant ([#749](https://github.com/philips-software/amp-embedded-infra-lib/issues/749)) ([ed39658](https://github.com/philips-software/amp-embedded-infra-lib/commit/ed3965834d98c8bb30fefeb594997bf9b5fec4cc))
* Pad 0xff when add hex and elf to upgrade pack ([#646](https://github.com/philips-software/amp-embedded-infra-lib/issues/646)) ([5c5d318](https://github.com/philips-software/amp-embedded-infra-lib/commit/5c5d3186c45e3463d57535a1d07cf011da91f6dc))
* Services.echo_console: parsing tokens of nested messages and arrays, formatting of messages, and properly close upon losing connection ([#712](https://github.com/philips-software/amp-embedded-infra-lib/issues/712)) ([4a69845](https://github.com/philips-software/amp-embedded-infra-lib/commit/4a69845e0b2ffa44a96b80a792db5a9b44e98742))
* Tcp packet fragmentation ([#700](https://github.com/philips-software/amp-embedded-infra-lib/issues/700)) ([c419e54](https://github.com/philips-software/amp-embedded-infra-lib/commit/c419e5473bdb46fa90bd7282614435f5ab511a10))
* Timer limited repeat ([#659](https://github.com/philips-software/amp-embedded-infra-lib/issues/659)) ([4f2a49e](https://github.com/philips-software/amp-embedded-infra-lib/commit/4f2a49ee501f358965bdb54737f666cf1bafb407))
* Trace outgoing echo calls ([#710](https://github.com/philips-software/amp-embedded-infra-lib/issues/710)) ([279bb62](https://github.com/philips-software/amp-embedded-infra-lib/commit/279bb6295d1d1c0d7fa9849e6a7ca04805ab84b0))
* UartUnix receiveData callback being called after destruction ([#677](https://github.com/philips-software/amp-embedded-infra-lib/issues/677)) ([65f164b](https://github.com/philips-software/amp-embedded-infra-lib/commit/65f164b480720379607497f61ad276f35d0474c2))

## [6.1.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v6.0.0...v6.1.0) (2024-05-01)


### Features

* Add connection factory with name resolver mbed tls ([#536](https://github.com/philips-software/amp-embedded-infra-lib/issues/536)) ([af200d2](https://github.com/philips-software/amp-embedded-infra-lib/commit/af200d2262340ed065ed36dade63ea9639210231))
* Add FlashHeterogenous ([#549](https://github.com/philips-software/amp-embedded-infra-lib/issues/549)) ([a0deadb](https://github.com/philips-software/amp-embedded-infra-lib/commit/a0deadb8bd6800b1cda2a1c28f3f4d2713b37c04))
* Add Segger RTT tracing output option ([#572](https://github.com/philips-software/amp-embedded-infra-lib/issues/572)) ([16529d7](https://github.com/philips-software/amp-embedded-infra-lib/commit/16529d773417547c2c08163eedf6fb8ff7035227))
* Changed compile definitions to be compatible with the gnu assembler ([#554](https://github.com/philips-software/amp-embedded-infra-lib/issues/554)) ([5a5e5dc](https://github.com/philips-software/amp-embedded-infra-lib/commit/5a5e5dca2cc522875b13f8a8ceebc73037dc0c94))
* Disabled documentation warning when compiling with AppleClang ([#618](https://github.com/philips-software/amp-embedded-infra-lib/issues/618)) ([5fd230a](https://github.com/philips-software/amp-embedded-infra-lib/commit/5fd230aa0c71787108fa7320dddc3478eee8b2ac))
* Services/network/HttpClientBasic is now able to process more than 1 request ([#576](https://github.com/philips-software/amp-embedded-infra-lib/issues/576)) ([0df2625](https://github.com/philips-software/amp-embedded-infra-lib/commit/0df26250e0e0894e7a3bb9af2d0306aa4d6cc312))


### Bug Fixes

* Avoid overflow when scheduling TimerSingleShot ([#612](https://github.com/philips-software/amp-embedded-infra-lib/issues/612)) ([ea4683c](https://github.com/philips-software/amp-embedded-infra-lib/commit/ea4683c464a2272936995bc89a9ff9bed506d1a7))
* Ble advertisement parser erroneous data handling ([#600](https://github.com/philips-software/amp-embedded-infra-lib/issues/600)) ([f6d6b5e](https://github.com/philips-software/amp-embedded-infra-lib/commit/f6d6b5efb7ee6bad5d13079310d40280803586c7))
* BufferingStreamReader OOB access and Echo segments calculated correctly ([#569](https://github.com/philips-software/amp-embedded-infra-lib/issues/569)) ([b1c1d12](https://github.com/philips-software/amp-embedded-infra-lib/commit/b1c1d12d8bb3414cfd52b6b295388c472c1f7f12))
* ConnectionMbedTls no longer calls DataReceived() with 0 bytes ([#585](https://github.com/philips-software/amp-embedded-infra-lib/issues/585)) ([cd74d66](https://github.com/philips-software/amp-embedded-infra-lib/commit/cd74d664717066664cbb99cc7619a7919dffbcac))
* Duplicate header guard HAL_UART_HOST_HPP ([#558](https://github.com/philips-software/amp-embedded-infra-lib/issues/558)) ([a8b1e63](https://github.com/philips-software/amp-embedded-infra-lib/commit/a8b1e639d42718fab274590a38f548ffe02270c0))
* Heap memory leak on SerializerFactory::OnHeap ([#561](https://github.com/philips-software/amp-embedded-infra-lib/issues/561)) ([0ed606b](https://github.com/philips-software/amp-embedded-infra-lib/commit/0ed606bb6fdb925e1511314d4f3b25ab19632a18))
* Networking on linux ([#594](https://github.com/philips-software/amp-embedded-infra-lib/issues/594)) ([972ff81](https://github.com/philips-software/amp-embedded-infra-lib/commit/972ff816320440f3ee837d14c50b8c8aa6a516d6))
* Repeated proto message incorrect maxMessageSize calculation ([#617](https://github.com/philips-software/amp-embedded-infra-lib/issues/617)) ([2d28a51](https://github.com/philips-software/amp-embedded-infra-lib/commit/2d28a51a94ab9f41bd776f16db47ed3ad8335e2c))
* Services/network/ConnectionMbedTls: Hostname() may not be invoked after ConnectionEstablished() ([#609](https://github.com/philips-software/amp-embedded-infra-lib/issues/609)) ([fcc469a](https://github.com/philips-software/amp-embedded-infra-lib/commit/fcc469aa899cac1fd712016cf8a0c05a89e27637))
* Services/network/WebSocketClientConnectionObserver: Don't close websocket connection after 1 minute ([#578](https://github.com/philips-software/amp-embedded-infra-lib/issues/578)) ([d2e0c05](https://github.com/philips-software/amp-embedded-infra-lib/commit/d2e0c05d916aeeb88551e42306161ce372bf1aa1))
* Timer jumped shall trigger next trigger time update ([9bbfb53](https://github.com/philips-software/amp-embedded-infra-lib/commit/9bbfb535061a56e76cf9e1aa037269030efff144))
* Timer jumped will trigger next trigger time update ([#590](https://github.com/philips-software/amp-embedded-infra-lib/issues/590)) ([9bbfb53](https://github.com/philips-software/amp-embedded-infra-lib/commit/9bbfb535061a56e76cf9e1aa037269030efff144))

## [6.0.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v5.0.1...v6.0.0) (2024-01-24)


### ⚠ BREAKING CHANGES

* refactor adc to support multiple samples ([#530](https://github.com/philips-software/amp-embedded-infra-lib/issues/530))

### Features

* Add ExecuteUntil to event dispatchers, add EventDispatcherThreadAware ([#526](https://github.com/philips-software/amp-embedded-infra-lib/issues/526)) ([d05d1f3](https://github.com/philips-software/amp-embedded-infra-lib/commit/d05d1f3fb8272ebe48407cfa42cfe9c938683106))
* Add targets in order upgrade pack ([#488](https://github.com/philips-software/amp-embedded-infra-lib/issues/488)) ([e528794](https://github.com/philips-software/amp-embedded-infra-lib/commit/e528794ef639b5884ade70aa79f6048c3a8ccf58))
* Added generic gatt dis characteristic uuid ([#457](https://github.com/philips-software/amp-embedded-infra-lib/issues/457)) ([be6fdde](https://github.com/philips-software/amp-embedded-infra-lib/commit/be6fddea702f47ef816fe4fc976cdd609c1fbe87))
* Added hal/generic/UartGeneric and hal/generic/SynchronousUartGeneric ([#535](https://github.com/philips-software/amp-embedded-infra-lib/issues/535)) ([799e0ee](https://github.com/philips-software/amp-embedded-infra-lib/commit/799e0eeae498521471a48724fee54564ecb295d5))
* Changed EMIL_ENABLE_GLOBAL_TRACING define to EMIL_ENABLE_TRACING and EMIL_DISABLE_TRACING ([#521](https://github.com/philips-software/amp-embedded-infra-lib/issues/521)) ([2d4eb48](https://github.com/philips-software/amp-embedded-infra-lib/commit/2d4eb489817fc36b35ff758bf4d9acbc3e7ceda5))
* Forward tags to scenario request handler ([#483](https://github.com/philips-software/amp-embedded-infra-lib/issues/483)) ([a66f711](https://github.com/philips-software/amp-embedded-infra-lib/commit/a66f711cd582fa099fe92db0d4995d2f052aba19))
* Made EventDispatcher and EventDispatcherWithWeakptr exception safe when executing an action ([#525](https://github.com/philips-software/amp-embedded-infra-lib/issues/525)) ([46a118c](https://github.com/philips-software/amp-embedded-infra-lib/commit/46a118c9d792981f282abcf8bb980bc754aa152b))
* Optional tracing ([#489](https://github.com/philips-software/amp-embedded-infra-lib/issues/489)) ([0c594d9](https://github.com/philips-software/amp-embedded-infra-lib/commit/0c594d954fa1e5d9458d0dbbbd8f186da735793a))
* Refactor adc to support multiple samples ([#530](https://github.com/philips-software/amp-embedded-infra-lib/issues/530)) ([419f636](https://github.com/philips-software/amp-embedded-infra-lib/commit/419f636bd76f2c0ee2f7524ca548e724bf479e27))


### Bug Fixes

* Handle echo message split over multiple streams ([#481](https://github.com/philips-software/amp-embedded-infra-lib/issues/481)) ([37d7878](https://github.com/philips-software/amp-embedded-infra-lib/commit/37d7878f709090e9d556e9b84c7bf6eeafa1c6e0))
* HttpClientBasic reporting error for reestablished connections ([#473](https://github.com/philips-software/amp-embedded-infra-lib/issues/473)) ([0619299](https://github.com/philips-software/amp-embedded-infra-lib/commit/0619299fb6330cd7cee92ac952fad229317f64f3))
* Incorrect handling of float numbers in json ([#478](https://github.com/philips-software/amp-embedded-infra-lib/issues/478)) ([c8ee456](https://github.com/philips-software/amp-embedded-infra-lib/commit/c8ee456e6936a76a1e7cc3ab18198b7def9d2834))
* Infra/util/Endian: fix comparison against C++ version ([#486](https://github.com/philips-software/amp-embedded-infra-lib/issues/486)) ([4fe74e5](https://github.com/philips-software/amp-embedded-infra-lib/commit/4fe74e5751c90eca2786d263cbf6bca1520a4aba))
* Null json value ([#470](https://github.com/philips-software/amp-embedded-infra-lib/issues/470)) ([e72d48f](https://github.com/philips-software/amp-embedded-infra-lib/commit/e72d48fd105cd8b9fd2cfe5d780a91e4591f89bd))
* Remove \r from end of line of certificates ([#510](https://github.com/philips-software/amp-embedded-infra-lib/issues/510)) ([7f581d8](https://github.com/philips-software/amp-embedded-infra-lib/commit/7f581d87f7eab9d0b4635c25886d9b100cac22a3))
* Remove virtual destructors reducing binary size ([#502](https://github.com/philips-software/amp-embedded-infra-lib/issues/502)) ([fc69a3c](https://github.com/philips-software/amp-embedded-infra-lib/commit/fc69a3c85b2a89018d4c9503378737a967912b31))
* ServiceForwarder with LimitedStreamReader ends up in infinite loop ([#524](https://github.com/philips-software/amp-embedded-infra-lib/issues/524)) ([9e7f949](https://github.com/philips-software/amp-embedded-infra-lib/commit/9e7f949e96493a2dd4240995b535b3c23d455e51))

## [5.0.1](https://github.com/philips-software/amp-embedded-infra-lib/compare/v5.0.0...v5.0.1) (2023-11-15)


### Bug Fixes

* Corrected incorrect destructor syntax ([#460](https://github.com/philips-software/amp-embedded-infra-lib/issues/460)) ([e01dd98](https://github.com/philips-software/amp-embedded-infra-lib/commit/e01dd985d0d4699dc859d3e8fc375c72dccf8a89))
* Various fixes for echo  ([#462](https://github.com/philips-software/amp-embedded-infra-lib/issues/462)) ([0062598](https://github.com/philips-software/amp-embedded-infra-lib/commit/006259893b8bd57b7c0796977cd96fc4bfbcc626))

## [5.0.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v4.0.0...v5.0.0) (2023-11-09)


### ⚠ BREAKING CHANGES

* generic pairing/bonding classes updated ([#330](https://github.com/philips-software/amp-embedded-infra-lib/issues/330))
* ble interface improvements ([#300](https://github.com/philips-software/amp-embedded-infra-lib/issues/300))

### Features

* Add protobuf/echo/ProtoMessageBuilder ([#416](https://github.com/philips-software/amp-embedded-infra-lib/issues/416)) ([f5260dd](https://github.com/philips-software/amp-embedded-infra-lib/commit/f5260dd65ae4adfea14755dfef04a18074441951))
* Add ServiceProxyResponseQueue ([#338](https://github.com/philips-software/amp-embedded-infra-lib/issues/338)) ([88cb197](https://github.com/philips-software/amp-embedded-infra-lib/commit/88cb197acb2f38d3b6fad00f88983cf15d49c864))
* Add streaming of little endian mac addresses ([#336](https://github.com/philips-software/amp-embedded-infra-lib/issues/336)) ([e3d7fd8](https://github.com/philips-software/amp-embedded-infra-lib/commit/e3d7fd8f12ad934b98a86a6b27d8f574049f12b3))
* Added SerialCommunicationLoopback ([#440](https://github.com/philips-software/amp-embedded-infra-lib/issues/440)) ([2c87dfb](https://github.com/philips-software/amp-embedded-infra-lib/commit/2c87dfb5ecd1e76669af69a97f80c29bfab773b9))
* Ble interface improvements ([#300](https://github.com/philips-software/amp-embedded-infra-lib/issues/300)) ([88a4689](https://github.com/philips-software/amp-embedded-infra-lib/commit/88a4689e8f08e2afe856170aa5b5036f69d1610c))
* Generic pairing/bonding classes updated ([#330](https://github.com/philips-software/amp-embedded-infra-lib/issues/330)) ([dbda405](https://github.com/philips-software/amp-embedded-infra-lib/commit/dbda405cc2ef2d356fbe707df5389042a49c7959))
* Removed Dac.hpp ([#439](https://github.com/philips-software/amp-embedded-infra-lib/issues/439)) ([4b52156](https://github.com/philips-software/amp-embedded-infra-lib/commit/4b5215609b9ee2a6ca72d8d660b8c797aa3e31c9))
* Support payloads bigger than the MaxSendStreamSize ([#331](https://github.com/philips-software/amp-embedded-infra-lib/issues/331)) ([c411f66](https://github.com/philips-software/amp-embedded-infra-lib/commit/c411f66f7ae972786a7fa1134989ab8e4f0631aa))
* Support streaming echo messages ([#435](https://github.com/philips-software/amp-embedded-infra-lib/issues/435)) ([07756bb](https://github.com/philips-software/amp-embedded-infra-lib/commit/07756bb41f068adbf3a2eb76adb2778fff5491f0))


### Bug Fixes

* Add acd sources to lwip ([#400](https://github.com/philips-software/amp-embedded-infra-lib/issues/400)) ([a4f68ef](https://github.com/philips-software/amp-embedded-infra-lib/commit/a4f68efdf19e7b556cb6fe2cba0165908f56be8c))
* Added workaround mbedtls and clang-cl incomatibility ([#441](https://github.com/philips-software/amp-embedded-infra-lib/issues/441)) ([063b595](https://github.com/philips-software/amp-embedded-infra-lib/commit/063b59508f1d09c2675b338c7b54d64934f7792c))
* Cpp:S6232 well-defined type-punning method should be used instead of a union-based one ([d809c17](https://github.com/philips-software/amp-embedded-infra-lib/commit/d809c173cacefd3bf2d661718111d5d301a95fc1))
* Destruction of HttpClientJson while resetting the reader resulted in memory corruption ([#404](https://github.com/philips-software/amp-embedded-infra-lib/issues/404)) ([ed8a8a0](https://github.com/philips-software/amp-embedded-infra-lib/commit/ed8a8a0e5893074fc56fde94cfdb003a870e930c))
* Detaching HttpClient while in HeaderAvailable resulted in a crash ([#406](https://github.com/philips-software/amp-embedded-infra-lib/issues/406)) ([a905a30](https://github.com/philips-software/amp-embedded-infra-lib/commit/a905a306be194c7cf6380e70cf83b668c8d27425))
* Enable service scoping of method invocations in services.echo_console ([#325](https://github.com/philips-software/amp-embedded-infra-lib/issues/325)) ([7090a40](https://github.com/philips-software/amp-embedded-infra-lib/commit/7090a407f50d89073c468381e5207f1c0f56b6c1))
* UpgradePackBuilderFacade setting mbedtls global memory pool on stack ([#324](https://github.com/philips-software/amp-embedded-infra-lib/issues/324)) ([ec567d5](https://github.com/philips-software/amp-embedded-infra-lib/commit/ec567d511f40eb3c0962ac4b6ac3479f64c0a871))
* UpgradePackBuilderFacade setting mbedtls global memory pool on stack, causing a crash when combined with ConnectionMbedTls ([ec567d5](https://github.com/philips-software/amp-embedded-infra-lib/commit/ec567d511f40eb3c0962ac4b6ac3479f64c0a871))

## [4.0.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v3.2.0...v4.0.0) (2023-06-02)


### ⚠ BREAKING CHANGES

* security for MessageCommunication ([#294](https://github.com/philips-software/amp-embedded-infra-lib/issues/294))

### Features

* Add documentation ([#223](https://github.com/philips-software/amp-embedded-infra-lib/issues/223)) ([d710807](https://github.com/philips-software/amp-embedded-infra-lib/commit/d7108073d4bc139899bbffd0f46de487d5f591ad))
* Merge upstream changes ([#279](https://github.com/philips-software/amp-embedded-infra-lib/issues/279)) ([9856f23](https://github.com/philips-software/amp-embedded-infra-lib/commit/9856f2304b818f69926db810aabadbd2c1a82659))
* Security for MessageCommunication ([#294](https://github.com/philips-software/amp-embedded-infra-lib/issues/294)) ([f6c3f56](https://github.com/philips-software/amp-embedded-infra-lib/commit/f6c3f56e73a8324f87476908a1ef07f243350093))


### Bug Fixes

* Correct order of destruction in EchoForwarderToSerial. ([#291](https://github.com/philips-software/amp-embedded-infra-lib/issues/291)) ([3267831](https://github.com/philips-software/amp-embedded-infra-lib/commit/32678313eb79ee84165c358cb392e5915323ab64))
* CucumberWireProtocolFormatter; max string value size does not fit into stepMatchArgumentsBuffer. ([#311](https://github.com/philips-software/amp-embedded-infra-lib/issues/311)) ([5504202](https://github.com/philips-software/amp-embedded-infra-lib/commit/55042025bfe5c631a2c247a6e90a23d0f437a2fb))
* Ensure forwarding constructors have constraints ([#290](https://github.com/philips-software/amp-embedded-infra-lib/issues/290)) ([5015938](https://github.com/philips-software/amp-embedded-infra-lib/commit/50159383787e330ea784b684da5f6dfc47b49113))
* GattClient notification ([#284](https://github.com/philips-software/amp-embedded-infra-lib/issues/284)) ([15ff387](https://github.com/philips-software/amp-embedded-infra-lib/commit/15ff3873f9f57169217c6a4337f9fac7d1b1f032))
* Line termination mismatch in hex files ([#307](https://github.com/philips-software/amp-embedded-infra-lib/issues/307)) ([47482c3](https://github.com/philips-software/amp-embedded-infra-lib/commit/47482c3b02e76d13437413cfb802e317439a4300))
* Remove superfluous &gt; from cmake/emil_xsltproc.cmake ([#276](https://github.com/philips-software/amp-embedded-infra-lib/issues/276)) ([be139b2](https://github.com/philips-software/amp-embedded-infra-lib/commit/be139b22aff7dd5998eba2d7c409302598f988fb))
* Usable memory loss in HttpClientBasic::Path ([#304](https://github.com/philips-software/amp-embedded-infra-lib/issues/304)) ([d5d4abf](https://github.com/philips-software/amp-embedded-infra-lib/commit/d5d4abf32050cf92bf7c55c5eb227007d04d88e3))

## [3.2.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v3.1.0...v3.2.0) (2023-04-21)


### Features

* Add websocket client example ([#235](https://github.com/philips-software/amp-embedded-infra-lib/issues/235)) ([d4aa174](https://github.com/philips-software/amp-embedded-infra-lib/commit/d4aa1740d7ccf2d4468d6afc0c54ed4d256636ce))
* Downgrade mbedtls to 3.2.1 from 3.3.0 ([#237](https://github.com/philips-software/amp-embedded-infra-lib/issues/237)) ([bdec832](https://github.com/philips-software/amp-embedded-infra-lib/commit/bdec83287eac3f7a27a9a559821584980633fcfc))
* Workaround OutputStream optimization issue with Visual Studio 2019 ([#258](https://github.com/philips-software/amp-embedded-infra-lib/issues/258)) ([ea3de1e](https://github.com/philips-software/amp-embedded-infra-lib/commit/ea3de1eeaf99649cdbf558cf11c650795662c2e9))


### Bug Fixes

* Decouple host and embedded builds ([#225](https://github.com/philips-software/amp-embedded-infra-lib/issues/225)) ([d443b16](https://github.com/philips-software/amp-embedded-infra-lib/commit/d443b165b0b2bc821735aa10e6c2fa392299f1fe))
* Protobuf/echo/EchoInstantiation: fix compilation errors ([#267](https://github.com/philips-software/amp-embedded-infra-lib/issues/267)) ([9b53dc1](https://github.com/philips-software/amp-embedded-infra-lib/commit/9b53dc1f77f944ce17d060a7d14fb5087f035677))

## [3.1.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v3.0.0...v3.1.0) (2023-03-23)


### Features

* **echo_console:** Add support for ECHO over websockets over http ([#230](https://github.com/philips-software/amp-embedded-infra-lib/issues/230)) ([b814f0e](https://github.com/philips-software/amp-embedded-infra-lib/commit/b814f0e6a85f2b5a3a70b01c114d2d9f5ef5d78d))
* **osal:** Add osal ([#82](https://github.com/philips-software/amp-embedded-infra-lib/issues/82)) ([3f5c568](https://github.com/philips-software/amp-embedded-infra-lib/commit/3f5c56868f63ea5d53da39caa63248b6536196b3))


### Bug Fixes

* Osx socket implementation ([#232](https://github.com/philips-software/amp-embedded-infra-lib/issues/232)) ([e127311](https://github.com/philips-software/amp-embedded-infra-lib/commit/e127311db5a33ab7110285794e2e728e3a3d4ed3))

## [3.0.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v2.2.1...v3.0.0) (2023-03-08)


### ⚠ BREAKING CHANGES

* add upgrade.pack_builder_instantations ([#190](https://github.com/philips-software/amp-embedded-infra-lib/issues/190))

### Features

* Add upgrade.pack_builder_instantations ([#190](https://github.com/philips-software/amp-embedded-infra-lib/issues/190)) ([5b6bf6f](https://github.com/philips-software/amp-embedded-infra-lib/commit/5b6bf6f0ebb6788c9a798a142aee3c15ddb25ee3))
* Compile on gcc windows ([#194](https://github.com/philips-software/amp-embedded-infra-lib/issues/194)) ([ab191f4](https://github.com/philips-software/amp-embedded-infra-lib/commit/ab191f4c830e7f534aeb7fd9991e112fd26d48c5))


### Bug Fixes

* Add check for availability of __has_cpp_attribute ([#218](https://github.com/philips-software/amp-embedded-infra-lib/issues/218)) ([98b5c8d](https://github.com/philips-software/amp-embedded-infra-lib/commit/98b5c8d89e7aab8819a4c2668be8aebe886cf303)), closes [#134](https://github.com/philips-software/amp-embedded-infra-lib/issues/134)
* Add missing overloads to JsonObjectFormatter ([#212](https://github.com/philips-software/amp-embedded-infra-lib/issues/212)) ([c4047c3](https://github.com/philips-software/amp-embedded-infra-lib/commit/c4047c3f974ba6e35bc5368dfee88ba6baf6ea9e))
* **external/protoc:** Download protoc for correct host architecture ([#214](https://github.com/philips-software/amp-embedded-infra-lib/issues/214)) ([6ed6bd1](https://github.com/philips-software/amp-embedded-infra-lib/commit/6ed6bd129cb33ce2627b8f5167eced74bc8656b3))
* **hal/windows:** Correct header sequence for UartPortFinder ([#209](https://github.com/philips-software/amp-embedded-infra-lib/issues/209)) ([d102e2b](https://github.com/philips-software/amp-embedded-infra-lib/commit/d102e2b5a732a9aa53ca17a0244739fc768c45a5))

## [2.2.1](https://github.com/philips-software/amp-embedded-infra-lib/compare/v2.2.0...v2.2.1) (2023-01-25)


### Bug Fixes

* Use gh cli to publish release assets ([#184](https://github.com/philips-software/amp-embedded-infra-lib/issues/184)) ([9de4c45](https://github.com/philips-software/amp-embedded-infra-lib/commit/9de4c453be231feea5f973968ad908355d8c6e43))

## [2.2.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v2.1.0...v2.2.0) (2023-01-24)


### Features

* Add cmake/emil_folderize.cmake ([#165](https://github.com/philips-software/amp-embedded-infra-lib/issues/165)) ([b3705c9](https://github.com/philips-software/amp-embedded-infra-lib/commit/b3705c947648fa3f492af58cbbd136083f5f3cf0))
* Allow external lwip ([#164](https://github.com/philips-software/amp-embedded-infra-lib/issues/164)) ([05ab97a](https://github.com/philips-software/amp-embedded-infra-lib/commit/05ab97afd339828da10bb6bea225cf5a09327617))
* Apply clang-format to all files ([#171](https://github.com/philips-software/amp-embedded-infra-lib/issues/171)) ([61455f9](https://github.com/philips-software/amp-embedded-infra-lib/commit/61455f92e156ad557d8461aa8fdd86ede55a0726))
* Update mbedtls from 3.2.1 to 3.3.0 ([#183](https://github.com/philips-software/amp-embedded-infra-lib/issues/183)) ([e51d7db](https://github.com/philips-software/amp-embedded-infra-lib/commit/e51d7dbf63226b06959a5927722aa64074a1981b))


### Bug Fixes

* **.vscode/tasks.json:** Call correct clangformat target ([#178](https://github.com/philips-software/amp-embedded-infra-lib/issues/178)) ([a3427b3](https://github.com/philips-software/amp-embedded-infra-lib/commit/a3427b302c24354a267d0b1bec74f79b17ba3d2d))
* **protobuf:** More granular control over excluded warnings ([354e15e](https://github.com/philips-software/amp-embedded-infra-lib/commit/354e15e872674a64f69b8bf6556701cba3b33cfc))
* Release asset upload ([#150](https://github.com/philips-software/amp-embedded-infra-lib/issues/150)) ([76b5fd1](https://github.com/philips-software/amp-embedded-infra-lib/commit/76b5fd1cfd9f552abd14666f3c153c1116661c1d))
* Use EMIL_MAYBE_UNUSED ([3d9834d](https://github.com/philips-software/amp-embedded-infra-lib/commit/3d9834d0e334c9472e83b2468071db144488a744))
* Use EMIL_MAYBE_UNUSED in version file generation ([#177](https://github.com/philips-software/amp-embedded-infra-lib/issues/177)) ([3d9834d](https://github.com/philips-software/amp-embedded-infra-lib/commit/3d9834d0e334c9472e83b2468071db144488a744))

## [2.1.0](https://github.com/philips-software/amp-embedded-infra-lib/compare/v1.3.0...v2.1.0) (2022-12-21)


### Features

* Add clusterfuzzlite action ([#113](https://github.com/philips-software/amp-embedded-infra-lib/issues/113)) ([7be93ab](https://github.com/philips-software/amp-embedded-infra-lib/commit/7be93ab7efb3823d673c068f50cc3780a1aa4db5))
* Add debug support to devcontainer ([ab92693](https://github.com/philips-software/amp-embedded-infra-lib/commit/ab926932f7879c63cc91042e45965bc2e344b00e))
* Add fuzz testing ([#109](https://github.com/philips-software/amp-embedded-infra-lib/issues/109)) ([23061b9](https://github.com/philips-software/amp-embedded-infra-lib/commit/23061b9f0082f5a7851dad1a3c25cbfb32c68f9c))
* Add openssf best practices badge ([#112](https://github.com/philips-software/amp-embedded-infra-lib/issues/112)) ([41528bd](https://github.com/philips-software/amp-embedded-infra-lib/commit/41528bd06b01612ec33793ae49d4f17ed3d92808))
* Add release-please action ([#147](https://github.com/philips-software/amp-embedded-infra-lib/issues/147)) ([45fa1e9](https://github.com/philips-software/amp-embedded-infra-lib/commit/45fa1e9148a7aa2fe758410d48cd195e30e20335))
* Add rpc example ([#141](https://github.com/philips-software/amp-embedded-infra-lib/issues/141)) ([0e0d709](https://github.com/philips-software/amp-embedded-infra-lib/commit/0e0d709b7354c4050ea9bbfba95bf206f8f30450))
* Enable installer package generation ([#138](https://github.com/philips-software/amp-embedded-infra-lib/issues/138)) ([169dd81](https://github.com/philips-software/amp-embedded-infra-lib/commit/169dd81ac8623390b917606bcdae35990789c9d5))
* Export mutation testing result to Sonar ([#105](https://github.com/philips-software/amp-embedded-infra-lib/issues/105)) ([e7f22cd](https://github.com/philips-software/amp-embedded-infra-lib/commit/e7f22cd4e11c44bc981c5af26414d491d5e23f3f))
* Fix fuzzing builds ([#125](https://github.com/philips-software/amp-embedded-infra-lib/issues/125)) ([4e34bc3](https://github.com/philips-software/amp-embedded-infra-lib/commit/4e34bc3e4fcc3a6aedfa10914c912ec9f6555383))
* Fix sonar findings ([#107](https://github.com/philips-software/amp-embedded-infra-lib/issues/107)) ([b2d3935](https://github.com/philips-software/amp-embedded-infra-lib/commit/b2d3935a176c5bc48f09a60ac7237d6926be33b1))
* Fix Sonar findings ([#129](https://github.com/philips-software/amp-embedded-infra-lib/issues/129)) ([455c787](https://github.com/philips-software/amp-embedded-infra-lib/commit/455c787e2ba856d6264967b1af5231a0c6dd18be))
* Generalize examples ([#131](https://github.com/philips-software/amp-embedded-infra-lib/issues/131)) ([dfeb251](https://github.com/philips-software/amp-embedded-infra-lib/commit/dfeb251aba7350a8d6964af9e4b60c2ae175dbfa))
* Hal unix ([#136](https://github.com/philips-software/amp-embedded-infra-lib/issues/136)) ([57817da](https://github.com/philips-software/amp-embedded-infra-lib/commit/57817da690591a9ba31ace66f7e88d6ae2ab73a7))
* Increase Gatt test coverage ([77d297e](https://github.com/philips-software/amp-embedded-infra-lib/commit/77d297e11004b995eb0648a47b7b803da8c36f8c))
* **infra/util/Endian.hpp:** Add constexpr, and endianness detection ([1120b48](https://github.com/philips-software/amp-embedded-infra-lib/commit/1120b4815410bf855163cff7ccc2dc33f3fb2b79))
* Port echo console ([#135](https://github.com/philips-software/amp-embedded-infra-lib/issues/135)) ([c175bae](https://github.com/philips-software/amp-embedded-infra-lib/commit/c175bae6fec44c61039013ff494c6ddfcc740a37))
* Update devcontainer ([7ed3b33](https://github.com/philips-software/amp-embedded-infra-lib/commit/7ed3b33d1d5113004f8172f180b6828d44f8c24f))
* Update mbedtls to v3.2.1 ([4739af3](https://github.com/philips-software/amp-embedded-infra-lib/commit/4739af351fb2a71493608f895aca529bd40c2e98))
* Update protobuf to 3.21.9.0 (v21.9) ([#106](https://github.com/philips-software/amp-embedded-infra-lib/issues/106)) ([76f8e77](https://github.com/philips-software/amp-embedded-infra-lib/commit/76f8e775344923ce984588acd359e1dc33903d3b))


### Bug Fixes

* Convert services/ble/test CMakeLists from ccola to plain CMake ([8c22f65](https://github.com/philips-software/amp-embedded-infra-lib/commit/8c22f65d6d95de109bfa3a9ac12b0a0fffbdc0ec))
* **devcontainer:** Select correct base image version ([#114](https://github.com/philips-software/amp-embedded-infra-lib/issues/114)) ([041d64b](https://github.com/philips-software/amp-embedded-infra-lib/commit/041d64b00f5f35d8ff2c3550fe7b69f31adfe32a))
* Flag false positive of cpp:S836 ([01b2599](https://github.com/philips-software/amp-embedded-infra-lib/commit/01b2599075e8b5a1ee1c943260b62f4c7856deb5))
* Include(CTest) should be called from top-level ([5163094](https://github.com/philips-software/amp-embedded-infra-lib/commit/5163094409620dd6488c89e759e82f2533575035))
* Increase coverage ([587b940](https://github.com/philips-software/amp-embedded-infra-lib/commit/587b940b2722158b780623a17db7c9fc6c4feeb5))
* **protoc:** Propagate link libraries in proto deps ([d609e66](https://github.com/philips-software/amp-embedded-infra-lib/commit/d609e667faedb0c20639107b0bc565aca855c94a))
* Sonar cpp:S128 ([d7b4776](https://github.com/philips-software/amp-embedded-infra-lib/commit/d7b4776bf65140f29ff9d426fc92b1331df0d6c9))
* Sonar cpp:S3519 ([58bcfbd](https://github.com/philips-software/amp-embedded-infra-lib/commit/58bcfbd3380669647a1a62a31332fb28971fb1dd))
* Sonar cpp:S5018 ([291443f](https://github.com/philips-software/amp-embedded-infra-lib/commit/291443f743ce58607956cdf2fbab232792bc81ac))
* Sonar cpp:S912 ([3063057](https://github.com/philips-software/amp-embedded-infra-lib/commit/30630579ab98341fc4f3523fed77c398b89a696e))
* Sonar cpp:S3491 ([bfc763e](https://github.com/philips-software/amp-embedded-infra-lib/commit/bfc763e8ccc09b7556d4482901e94dff357fb2e1))
* **TestJson:** Warning on signed overflow ([45d7ef2](https://github.com/philips-software/amp-embedded-infra-lib/commit/45d7ef2a5d699e9ccb8ff0881fe67562ebafdcda))

## [1.3.0]

### Changed

- hal/interfaces/AnalogToDigitalPin; increased ADC results to int32_t
- services/network/Multicast.hpp; added DatagramExchange to interface, on BSD/WinSock implementations we need the actual socket to join a multicast group

### Fixed

- services/network/ConnectionMbedTls; On CloseAndDestroy, empty buffers before forwarding close request
- services/util/Terminal; fixed crash by using services::Tracer to write data to the console, synchronously

### Added

- .travis-ci.yml; Travis-CI build pipeline
- .gitattributes; Ignore external vendor packages in language analysis on GitHub
- https_client example
- services::HttpClientJson; base class to easily interact with REST services exposing large payloads. Uses infra::JsonStreamingObjectParser
- services/network/ExclusiveConnection; only allow one active connection at a time
- protobuf/protoc_echo_plugin: Support enums
- hal::UartWindows; hal::SerialCommunication implementation for Windows serial port
- services::SerialServer; TCP/IP <--> UART bridge, see [serial_net](examples/serial_net) example
- services::WebSocketClientConnectionObserver; WebSocket client support
- services::WebSocketServerConnectionObserver; WebSocket server support
- Support for Linux host builds with GCC

## [1.2.0]

- Initial open source version of amp-embedded-infra-lib
