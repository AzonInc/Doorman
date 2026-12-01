---
description: Audio extension board for the Doorman S3
---

# Audio Extension Board

<div style="display: flex; flex-direction: row; flex-wrap: wrap; justify-content: space-between; gap: 20px;align-items: center;" markdown>
   <div style="min-width:260px;flex: 1 1 260px;" markdown>

This extension board is meant to add full audio capability to your Doorman S3, so you can both listen and transmit audio back through the intercom bus.

The board is built around the [ES8311](http://www.everest-semi.com/pdf/ES8311%20PB.pdf) audio codec, which handles analog-to-digital and digital-to-analog conversion and is intended for two-way audio with echo cancellation.

   </div>
   <div style="min-width: 185px;max-width:200px;flex: 1 1 185px;" markdown>
        <img style="" src="/audio-extension-alt.png">
   </div>
</div>

::: warning IN DEVELOPMENT
The audio extension is not finished yet. Audio output is currently too weak because only about half of the signal reaches the bus. See the [changelog](../../changelog/extension-audio) for the state of each revision.
:::

::: danger LIMITATIONS
The extension board connector on the Doorman core board was introduced with revision `2.0.0` and is unfortunately not available on earlier versions. A Doorman core board of revision `2.x.x` is required in order to connect extension boards.
:::

## Help finish the audio extension {#campaign}

Several board revisions have not solved the audio problem. Analog audio on a line that carries power and data at the same time is beyond my own expertise, so I want to bring in professional analog and audio engineers. A GoFundMe campaign is meant to make that possible.

<AudioCampaign />

**What the money is for**
- Analog and audio specialists for fault analysis and a revised circuit design
- Prototype boards, components and assembly
- Testing on real intercom systems and measurement equipment
- Fees and a reserve

**What to know before you donate**
- A donation is a voluntary contribution and not a pre-order. Donation receipts cannot be issued.
- There is no fixed date and no guarantee of success or of compatibility with every intercom.
- I will report on progress regularly, including when something fails. The results will be published as open source.
- Any money left over goes into further Doorman development.

The campaign page is in German.

**No money to spare?** Sharing the campaign helps too. If you have experience with analog design, please get in touch on [Discord](https://discord.gg/t2d34dvmBf).

## Assembly

Simply plug the extension board into the 2×7-pin connector on the Doorman core board. It's very easy — just follow the video guide below.

<video controls autoplay loop src="./video.mp4" />