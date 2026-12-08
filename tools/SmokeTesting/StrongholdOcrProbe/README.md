# Shop refresh cost replay

Build with `-DBUILD_STRONGHOLD_OCR_PROBE=ON`, then run the `stronghold_ocr_probe` target against a packaged resource root and a real 16:9 screenshot:

```sh
stronghold_ocr_probe /path/to/package /path/to/shop-frame.png 1
stronghold_ocr_probe /path/to/package /path/to/non-shop-frame.png missing
```

The package root must contain `resource/` with OCR models and this branch's `StrongholdProtocol.json`. The tool exits with 0 only when the OCR result matches the expected value. It deliberately rejects other aspect ratios: stretching a board screenshot can make an unrelated number appear inside the price region. Use full frames from each game UI theme, and add samples for free and higher-cost refreshes before claiming those prices work. This checks recognition only; it does not verify a click or a game outcome.
