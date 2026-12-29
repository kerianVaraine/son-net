**son-et - electromagnetic landscapes no.6(?)**
sonification of mobile device radio signals

in progress piece using your mobiles wifi, bluetooth and cell radio detections to drive synth parameters. to be consumed solo with headphones, but some fun can be had if multiple people have it running in the same space with mobile hotspot turned on.

we are surrounded by all sorts of electromagnetic signals, and I think they sound cool [electomagnetic landscape no.4](https://soundcloud.com/kerian-varaine/electromagnetic-landscape-no-4), but I thought they could also be used to drive synth parameters, so here we are.

*TEXT TODO: proper art wank*

to start: select the radios you want to listen too, tap start. should be good to go?

**permissions** are asked for on first load are to get access to the recievers on your device, and for it to run in the background. It asks for Bluetooth Scan/Connect, Nearby Wi-Fi, Precise Location and Notifications.

This was created by me and the slopbots named Muse ember 1.1 and Deepseek Flash v4 in Openchamber. For coding agent readme, see README-SLOPBOTS.md

It uses the [FAUST](https://faust.grame.fr/) dsp language for synthesis, along with their [MCP server](https://github.com/grame-cncm/faust-agent-kit) for the slopbots to work with. I was surprised at how far they have come to generating faust code. Flutter for the front end.

NEXT STEPs: 
sound design - get the mobile app to speak OSC or midi and get the sound design right on the laptop before pushing to app. Likely draft in Pure Data  and convert to Faust, or keep working with Faust. explore other synthesis types, even sample based ones.

test with multiple users in same environment - this should be quite cool - expose some synth parameters to distinguish between users and have some engagement.

License?
This is technically art, so don't just steal it outright (why would you?) - steal it, make it better and give references where possible. 

chur