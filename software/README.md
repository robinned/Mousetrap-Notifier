## Some notes

 - All programs are arduino programs
 - The way the SSL_client library verifies SSL certificates requires "trust anchors". these are in the file trust_anchors.h. I don't know if these will eventually stop working, so refer to https://github.com/OPEnSLab-OSU/SSLClient/blob/master/TrustAnchors.md to remake them if that happens.

## Programs

 - Mousetrapv2
	 - The main program
 - sendMessage
	 - Demonstrates how the SSLClient library is used to send a message to discord
 - SD_content_reader
	 - reads contents of SD card. Useful for checking if SD card is properly formatted

 ## Environment Setup 
1. Follow Sparkfun's guide to set up the Arduino IDE for programming the Redboard Turbo
2. Install the SD library (Find in the arduino IDE library manager)
3. Install the EthernetLarge library (find at https://github.com/OPEnSLab-OSU/EthernetLarge)
4. Install the SSLClient_RTURBO library (find in the Nonstandard Libraries folder) (This is a modified version of OPEnSLab's SSLClient library that is compatible with the Redboard turbo)

## What to put on the SD Card
4 files need to be on the SD card in order for everything to work: messages.txt, tokens.txt, ids.txt, and config.txt. All files must be terminated with a newline.
### config.txt
where some basic configuration options are set. It must have two lines

Line 1: Either "Armed on open" or "Armed on close". Case matters. Set according to if traps are ready to capture mice (or armed) when their circuit is open or closed.

Line 2: Time (in ms) that a trap must remain triggered in order for a message to be sent

### messages.txt
messages that are sent when a given trap triggers. There should be 7 lines, with a message on each line. First line is for trap 0, second for trap 2, and so on.
Important to note is that what is typed in is what appears in the HTTPS request, which is not necessarily what is actually put in discord. As long as you stick to a single line message with only alphanumeric characters and basic punctuation, you should be fine.

### ids.txt
The webhook IDs that correspond to each trap. First line is for trap 0, second for trap 2, and so on.
The ID for a given webhook is embedded in the webhook link that can be copied from discord. For example, the ID in the following webhook link is "1421722775537717288" 

    https://discord.com/api/webhooks/1421722775537717288/TwYGoYnYZlco9Gm1dVTerbLHLmBM91TmSxOr4MBXsTQKB9V8Ml-Cho0GecT4qnSZQllU

### tokens.txt
The webhook tokens that correspond to each trap. First line is for trap 0, second for trap 2, and so on.
Like the webhook ID, a webhook's token is embedded in it's link. The token is what is after the ID in the link. For example, the ID in the following webhook link is "TwYGoYnYZlco9Gm1dVTerbLHLmBM91TmSxOr4MBXsTQKB9V8Ml-Cho0GecT4qnSZQllU"


    https://discord.com/api/webhooks/1421722775537717288/TwYGoYnYZlco9Gm1dVTerbLHLmBM91TmSxOr4MBXsTQKB9V8Ml-Cho0GecT4qnSZQllU



