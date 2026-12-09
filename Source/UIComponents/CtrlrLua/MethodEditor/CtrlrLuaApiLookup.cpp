#include "CtrlrLuaApiLookup.h"

CtrlrLuaApiLookup::CtrlrLuaApiLookup() {
    // --- AffineTransform ---
    {
        ApiClass cls;
        cls.name = "AffineTransform";
		cls.methods.push_back({"translated", "instance", "()", 1});
		cls.methods.push_back({"rotated", "instance", "(float)", 1});
		cls.methods.push_back({"rotated", "instance", "(float, float, float)", 2});
		cls.methods.push_back({"scaled", "instance", "(float, float)", 1});
		cls.methods.push_back({"scaled", "instance", "(float, float, float, float)", 2});
		cls.methods.push_back({"sheared", "instance", "()", 1});
		cls.methods.push_back({"inverted", "instance", "()", 1});
		cls.methods.push_back({"followedBy", "instance", "()", 1});
		cls.methods.push_back({"isIdentity", "instance", "()", 1});
		cls.methods.push_back({"isSingularity", "instance", "()", 1});
		cls.methods.push_back({"isOnlyTranslation", "instance", "()", 1});
		cls.methods.push_back({"getTranslationX", "instance", "()", 1});
		cls.methods.push_back({"getTranslationY", "instance", "()", 1});
		cls.methods.push_back({"getScaleFactor", "instance", "()", 1});
		cls.methods.push_back({"translation", "instance", "()", 1});
		cls.staticMethods.push_back({"translation", "static", "(float, float)", 1});
		cls.staticMethods.push_back({"rotation", "static", "(float)", 1});
		cls.staticMethods.push_back({"rotation", "static", "(float, float, float)", 2});
		cls.staticMethods.push_back({"scale", "static", "(float)", 1});
		cls.staticMethods.push_back({"scale", "static", "(float, float)", 2});
		cls.staticMethods.push_back({"scale", "static", "(float, float, float, float)", 3});
		cls.staticMethods.push_back({"shear", "static", "(float, float)", 1});
		cls.staticMethods.push_back({"verticalFlip", "static", "(float)", 1});
		cls.staticMethods.push_back({"fromTargetPoints", "static", "(float, float, float, float, float, float)", 1});
		classMap[cls.name] = cls;
	}

	// --- AiffAudioFormat ---
	{
		ApiClass cls;
		cls.name = "AiffAudioFormat";
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"createWriterFor", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 2});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"canHandleFile", "instance", "()", 2});
		cls.methods.push_back({"createReaderFor", "instance", "()", 2});
		cls.methods.push_back({"createWriterFor", "instance", "()", 2});
		cls.methods.push_back({"replaceMetadataInFile", "instance", "()", 1});
		cls.methods.push_back({"createBWAVMetadata", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 3});
		cls.methods.push_back({"canHandleFile", "instance", "()", 3});
		cls.methods.push_back({"createReaderFor", "instance", "()", 3});
		cls.methods.push_back({"createWriterFor", "instance", "()", 3});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"estimateOggFileQuality", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 4});
		cls.methods.push_back({"canDoMono", "instance", "()", 4});
		cls.methods.push_back({"canHandleFile", "instance", "()", 4});
		cls.methods.push_back({"createReaderFor", "instance", "()", 4});
		cls.methods.push_back({"createWriterFor", "instance", "()", 4});
		cls.methods.push_back({"isCompressed", "instance", "()", 2});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 2});
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 5});
		cls.methods.push_back({"canDoStereo", "instance", "()", 5});
		cls.methods.push_back({"canDoMono", "instance", "()", 5});
		cls.methods.push_back({"isCompressed", "instance", "()", 3});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 6});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 5});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AsyncUpdater ---
	{
		ApiClass cls;
		cls.name = "AsyncUpdater";
		cls.methods.push_back({"triggerAsyncUpdate", "instance", "()", 1});
		cls.methods.push_back({"cancelPendingUpdate", "instance", "()", 1});
		cls.methods.push_back({"handleUpdateNowIfNeeded", "instance", "()", 1});
		cls.methods.push_back({"isUpdatePending", "instance", "()", 1});
		cls.methods.push_back({"handleAsyncUpdate", "instance", "()", 1});
		cls.methods.push_back({"xor", "instance", "()", 1});
		cls.methods.push_back({"and", "instance", "()", 1});
		cls.methods.push_back({"or", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"isZero", "instance", "()", 1});
		cls.methods.push_back({"isOne", "instance", "()", 1});
		cls.methods.push_back({"toInteger", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clearBit", "instance", "()", 1});
		cls.methods.push_back({"setBit", "instance", "(int)", 1});
		cls.methods.push_back({"setBit", "instance", "()", 2});
		cls.methods.push_back({"setRange", "instance", "()", 1});
		cls.methods.push_back({"insertBit", "instance", "()", 1});
		cls.methods.push_back({"getBitRange", "instance", "()", 1});
		cls.methods.push_back({"getBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"setBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"shiftBits", "instance", "()", 1});
		cls.methods.push_back({"countNumberOfSetBits", "instance", "()", 1});
		cls.methods.push_back({"findNextSetBit", "instance", "()", 1});
		cls.methods.push_back({"findNextClearBit", "instance", "()", 1});
		cls.methods.push_back({"getHighestBit", "instance", "()", 1});
		cls.methods.push_back({"compare", "instance", "()", 1});
		cls.methods.push_back({"compareAbsolute", "instance", "()", 1});
		cls.methods.push_back({"divideBy", "instance", "()", 1});
		cls.methods.push_back({"findGreatestCommonDivisor", "instance", "()", 1});
		cls.methods.push_back({"exponentModulo", "instance", "()", 1});
		cls.methods.push_back({"inverseModulo", "instance", "()", 1});
		cls.methods.push_back({"isNegative", "instance", "()", 1});
		cls.methods.push_back({"setNegative", "instance", "()", 1});
		cls.methods.push_back({"negate", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"parseString", "instance", "()", 1});
		cls.methods.push_back({"toMemoryBlock", "instance", "()", 1});
		cls.methods.push_back({"loadFromMemoryBlock", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AttributedString ---
	{
		ApiClass cls;
		cls.name = "AttributedString";
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"append", "instance", "()", 1});
		cls.methods.push_back({"append", "instance", "(String, Font)", 2});
		cls.methods.push_back({"append", "instance", "(String, Colour)", 3});
		cls.methods.push_back({"append", "instance", "(String, Font, Colour)", 4});
		cls.methods.push_back({"append", "instance", "(AttributedString)", 5});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"getJustification", "instance", "()", 1});
		cls.methods.push_back({"setJustification", "instance", "()", 1});
		cls.methods.push_back({"getWordWrap", "instance", "()", 1});
		cls.methods.push_back({"setWordWrap", "instance", "()", 1});
		cls.methods.push_back({"getReadingDirection", "instance", "()", 1});
		cls.methods.push_back({"setReadingDirection", "instance", "()", 1});
		cls.methods.push_back({"getLineSpacing", "instance", "()", 1});
		cls.methods.push_back({"setLineSpacing", "instance", "()", 1});
		cls.methods.push_back({"getNumAttributes", "instance", "()", 1});
		cls.methods.push_back({"getAttribute", "instance", "()", 1});
		cls.methods.push_back({"setColour", "instance", "(Range<int>, Colour)", 1});
		cls.methods.push_back({"setColour", "instance", "(Colour)", 2});
		cls.methods.push_back({"setFont", "instance", "(Range<int>, Font)", 1});
		cls.methods.push_back({"setFont", "instance", "(Font)", 2});
		classMap[cls.name] = cls;
	}

	// --- AudioFormat ---
	{
		ApiClass cls;
		cls.name = "AudioFormat";
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AudioFormatReader ---
	{
		ApiClass cls;
		cls.name = "AudioFormatReader";
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AudioFormatWriter ---
	{
		ApiClass cls;
		cls.name = "AudioFormatWriter";
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AudioPlayHead ---
	{
		ApiClass cls;
		cls.name = "AudioPlayHead";
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
        classMap[cls.name] = cls;
	}

	// --- AudioSampleBuffer ---
	{
		ApiClass cls;
        cls.name = "AudioSampleBuffer";
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getNumSamples", "instance", "()", 1});
		cls.methods.push_back({"getSampleData", "instance", "(int)", 1});
		cls.methods.push_back({"getSampleData", "instance", "(int, int)", 2});
		cls.methods.push_back({"getArrayOfChannels", "instance", "()", 1});
		cls.methods.push_back({"getArrayOfWritePointers", "instance", "()", 1});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setDataToReferTo", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"clear", "instance", "()", 3});
		cls.methods.push_back({"applyGain", "instance", "()", 1});
		cls.methods.push_back({"applyGain", "instance", "(int, int, float)", 2});
		cls.methods.push_back({"applyGainRamp", "instance", "()", 1});
		cls.methods.push_back({"addFrom", "instance", "(int, int, AudioSampleBuffer, int, int, int, float)", 1});
		cls.methods.push_back({"addFrom", "instance", "(int, int, float *, int, float)", 2});
		cls.methods.push_back({"addFromWithRamp", "instance", "(int, int, float *, int, float, float)", 1});
		cls.methods.push_back({"copyFrom", "instance", "(int, int, AudioSampleBuffer, int, int, int)", 1});
		cls.methods.push_back({"copyFrom", "instance", "(int, int, float *, int)", 2});
		cls.methods.push_back({"copyFrom", "instance", "(int, int, float *, int, float)", 3});
		cls.methods.push_back({"copyFromWithRamp", "instance", "(int, int, float *, int, float, float)", 1});
		cls.methods.push_back({"findMinMax", "instance", "()", 1});
		cls.methods.push_back({"getMagnitude", "instance", "(int, int, int)", 1});
		cls.methods.push_back({"getMagnitude", "instance", "(int, int)", 2});
		cls.methods.push_back({"getRMSLevel", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 4});
		cls.methods.push_back({"setSource", "instance", "()", 1});
		cls.methods.push_back({"setReader", "instance", "(AudioFormatReader *, int64)", 1});
		cls.methods.push_back({"reset", "instance", "()", 1});
		cls.methods.push_back({"addBlock", "instance", "()", 1});
		cls.methods.push_back({"loadFrom", "instance", "()", 1});
		cls.methods.push_back({"saveTo", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 2});
		cls.methods.push_back({"getTotalLength", "instance", "()", 1});
		cls.methods.push_back({"drawChannel", "instance", "()", 1});
		cls.methods.push_back({"drawChannels", "instance", "()", 1});
		cls.methods.push_back({"isFullyLoaded", "instance", "()", 1});
		cls.methods.push_back({"getProportionComplete", "instance", "()", 1});
		cls.methods.push_back({"getNumSamplesFinished", "instance", "()", 1});
		cls.methods.push_back({"getApproximatePeak", "instance", "()", 1});
		cls.methods.push_back({"getApproximateMinMax", "instance", "()", 1});
		cls.methods.push_back({"getHashCode", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- AudioThumbnail ---
	{
		ApiClass cls;
		cls.name = "AudioThumbnail";
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"setSource", "instance", "()", 1});
		cls.methods.push_back({"setReader", "instance", "(AudioFormatReader *, int64)", 1});
		cls.methods.push_back({"reset", "instance", "()", 1});
		cls.methods.push_back({"addBlock", "instance", "()", 1});
		cls.methods.push_back({"loadFrom", "instance", "()", 1});
		cls.methods.push_back({"saveTo", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getTotalLength", "instance", "()", 1});
		cls.methods.push_back({"drawChannel", "instance", "()", 1});
		cls.methods.push_back({"drawChannels", "instance", "()", 1});
		cls.methods.push_back({"isFullyLoaded", "instance", "()", 1});
		cls.methods.push_back({"getProportionComplete", "instance", "()", 1});
		cls.methods.push_back({"getNumSamplesFinished", "instance", "()", 1});
		cls.methods.push_back({"getApproximatePeak", "instance", "()", 1});
		cls.methods.push_back({"getApproximateMinMax", "instance", "()", 1});
		cls.methods.push_back({"getHashCode", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"clear", "instance", "()", 3});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"getNumEvents", "instance", "()", 1});
		cls.methods.push_back({"addEvent", "instance", "(MidiMessage, int)", 1});
		cls.methods.push_back({"addEvents", "instance", "(MidiBuffer, int, int, int)", 1});
		cls.methods.push_back({"getFirstEventTime", "instance", "()", 1});
		cls.methods.push_back({"getLastEventTime", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"ensureSize", "instance", "()", 1});
		cls.methods.push_back({"setNextSamplePosition", "instance", "()", 1});
		cls.methods.push_back({"getNextEvent", "instance", "(MidiMessage, int)", 1});
		classMap[cls.name] = cls;
	}

	// --- AudtioThumbnailCache ---
	{
		ApiClass cls;
		cls.name = "AudtioThumbnailCache";
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- BigInteger ---
	{
		ApiClass cls;
		cls.name = "BigInteger";
		cls.methods.push_back({"xor", "instance", "()", 1});
		cls.methods.push_back({"and", "instance", "()", 1});
		cls.methods.push_back({"or", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"isZero", "instance", "()", 1});
		cls.methods.push_back({"isOne", "instance", "()", 1});
		cls.methods.push_back({"toInteger", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clearBit", "instance", "()", 1});
		cls.methods.push_back({"setBit", "instance", "()", 1});
		cls.methods.push_back({"setBit", "instance", "()", 2});
		cls.methods.push_back({"setRange", "instance", "()", 1});
		cls.methods.push_back({"insertBit", "instance", "()", 1});
		cls.methods.push_back({"getBitRange", "instance", "()", 1});
		cls.methods.push_back({"getBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"setBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"shiftBits", "instance", "()", 1});
		cls.methods.push_back({"countNumberOfSetBits", "instance", "()", 1});
		cls.methods.push_back({"findNextSetBit", "instance", "()", 1});
		cls.methods.push_back({"findNextClearBit", "instance", "()", 1});
		cls.methods.push_back({"getHighestBit", "instance", "()", 1});
		cls.methods.push_back({"compare", "instance", "()", 1});
		cls.methods.push_back({"compareAbsolute", "instance", "()", 1});
		cls.methods.push_back({"divideBy", "instance", "()", 1});
		cls.methods.push_back({"findGreatestCommonDivisor", "instance", "()", 1});
		cls.methods.push_back({"exponentModulo", "instance", "()", 1});
		cls.methods.push_back({"inverseModulo", "instance", "()", 1});
		cls.methods.push_back({"isNegative", "instance", "()", 1});
		cls.methods.push_back({"setNegative", "instance", "()", 1});
		cls.methods.push_back({"negate", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"parseString", "instance", "()", 1});
		cls.methods.push_back({"toMemoryBlock", "instance", "()", 1});
		cls.methods.push_back({"loadFromMemoryBlock", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CharPointer_UTF8 ---
	{
		ApiClass cls;
		cls.name = "CharPointer_UTF8";
		cls.methods.push_back({"getAddress", "instance", "()", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getAllKeys", "instance", "()", 1});
		cls.methods.push_back({"getAllValues", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 2});
		cls.methods.push_back({"setIgnoresCase", "instance", "()", 1});
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 1});
		cls.methods.push_back({"length", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 2});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 2});
		cls.methods.push_back({"addArray", "instance", "()", 2});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"remove", "instance", "()", 3});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 2});
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "()", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "()", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Colour ---
	{
		ApiClass cls;
		cls.name = "Colour";
		cls.methods.push_back({"getRed", "instance", "()", 1});
		cls.methods.push_back({"getGreen", "instance", "()", 1});
		cls.methods.push_back({"getBlue", "instance", "()", 1});
		cls.methods.push_back({"getFloatRed", "instance", "()", 1});
		cls.methods.push_back({"getFloatGreen", "instance", "()", 1});
		cls.methods.push_back({"getFloatBlue", "instance", "()", 1});
		cls.methods.push_back({"getARGB", "instance", "()", 1});
		cls.methods.push_back({"getAlpha", "instance", "()", 1});
		cls.methods.push_back({"getFloatAlpha", "instance", "()", 1});
		cls.methods.push_back({"isOpaque", "instance", "()", 1});
		cls.methods.push_back({"isTransparent", "instance", "()", 1});
		cls.methods.push_back({"withAlpha", "instance", "(float)", 1});
		cls.methods.push_back({"withMultipliedAlpha", "instance", "()", 1});
		cls.methods.push_back({"overlaidWith", "instance", "()", 1});
		cls.methods.push_back({"interpolatedWith", "instance", "()", 1});
		cls.methods.push_back({"getHue", "instance", "()", 1});
		cls.methods.push_back({"getSaturation", "instance", "()", 1});
		cls.methods.push_back({"withHue", "instance", "()", 1});
		cls.methods.push_back({"withSaturation", "instance", "()", 1});
		cls.methods.push_back({"withBrightness", "instance", "()", 1});
		cls.methods.push_back({"withRotatedHue", "instance", "()", 1});
		cls.methods.push_back({"withMultipliedSaturation", "instance", "()", 1});
		cls.methods.push_back({"withMultipliedBrightness", "instance", "()", 1});
		cls.methods.push_back({"brighter", "instance", "()", 1});
		cls.methods.push_back({"darker", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"toDisplayString", "instance", "()", 1});
		cls.staticMethods.push_back({"fromRGB", "static", "()", 1});
		cls.staticMethods.push_back({"fromRGBA", "static", "()", 1});
		cls.staticMethods.push_back({"fromFloatRGBA", "static", "()", 1});
		cls.staticMethods.push_back({"fromHSV", "static", "()", 1});
		cls.staticMethods.push_back({"contrasting", "static", "(Colour, Colour)", 1});
		cls.staticMethods.push_back({"greyLevel", "static", "(float)", 1});
		cls.staticMethods.push_back({"fromString", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ColourGradient ---
	{
		ApiClass cls;
		cls.name = "ColourGradient";
		cls.methods.push_back({"clearColours", "instance", "()", 1});
		cls.methods.push_back({"addColour", "instance", "()", 1});
		cls.methods.push_back({"removeColour", "instance", "()", 1});
		cls.methods.push_back({"multiplyOpacity", "instance", "()", 1});
		cls.methods.push_back({"getNumColours", "instance", "()", 1});
		cls.methods.push_back({"getColourPosition", "instance", "()", 1});
		cls.methods.push_back({"getColour", "instance", "()", 1});
		cls.methods.push_back({"setColour", "instance", "()", 1});
		cls.methods.push_back({"getColourAtPosition", "instance", "()", 1});
		cls.methods.push_back({"isOpaque", "instance", "()", 1});
		cls.methods.push_back({"isInvisible", "instance", "()", 1});
		cls.methods.push_back({"isColour", "instance", "()", 1});
		cls.methods.push_back({"isGradient", "instance", "()", 1});
		cls.methods.push_back({"isTiledImage", "instance", "()", 1});
		cls.methods.push_back({"setColour", "instance", "()", 2});
		cls.methods.push_back({"setGradient", "instance", "()", 1});
		cls.methods.push_back({"setTiledImage", "instance", "()", 1});
		cls.methods.push_back({"setOpacity", "instance", "()", 1});
		cls.methods.push_back({"getOpacity", "instance", "()", 1});
		cls.methods.push_back({"isInvisible", "instance", "()", 2});
		cls.methods.push_back({"createCopy", "instance", "()", 1});
		cls.methods.push_back({"draw", "instance", "()", 1});
		cls.methods.push_back({"drawAt", "instance", "()", 1});
		cls.methods.push_back({"drawWithin", "instance", "()", 1});
		cls.methods.push_back({"setOriginWithOriginalSize", "instance", "()", 1});
		cls.methods.push_back({"setTransformToFit", "instance", "()", 1});
		cls.methods.push_back({"getParent", "instance", "()", 1});
		cls.methods.push_back({"createFromImageFile", "instance", "()", 1});
		cls.methods.push_back({"getDrawableBounds", "instance", "()", 1});
		cls.staticMethods.push_back({"createFromImageData", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageDataStream", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageFile", "static", "()", 1});
		cls.staticMethods.push_back({"createFromSVG", "static", "()", 1});
		cls.staticMethods.push_back({"toDrawableComposite", "static", "()", 1});
		cls.staticMethods.push_back({"setBoundingBox", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		cls.staticMethods.push_back({"resetBoundingBoxToContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"getContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"setContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"resetContentAreaAndBoundingBoxToFitChildren", "static", "()", 1});
		cls.staticMethods.push_back({"createCopy", "static", "()", 1});
		cls.staticMethods.push_back({"getDrawableBounds", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Component ---
	{
		ApiClass cls;
		cls.name = "Component";
		cls.methods.push_back({"setName", "instance", "()", 1});
		cls.methods.push_back({"getComponentID", "instance", "()", 1});
		cls.methods.push_back({"setComponentID", "instance", "()", 1});
		cls.methods.push_back({"setVisible", "instance", "()", 1});
		cls.methods.push_back({"isVisible", "instance", "()", 1});
		cls.methods.push_back({"visibilityChanged", "instance", "()", 1});
		cls.methods.push_back({"isShowing", "instance", "()", 1});
		cls.methods.push_back({"addToDesktop", "instance", "()", 1});
		cls.methods.push_back({"removeFromDesktop", "instance", "()", 1});
		cls.methods.push_back({"isOnDesktop", "instance", "()", 1});
		cls.methods.push_back({"getPeer", "instance", "()", 1});
		cls.methods.push_back({"userTriedToCloseWindow", "instance", "()", 1});
		cls.methods.push_back({"minimisationStateChanged", "instance", "()", 1});
		cls.methods.push_back({"toFront", "instance", "()", 1});
		cls.methods.push_back({"toBack", "instance", "()", 1});
		cls.methods.push_back({"toBehind", "instance", "()", 1});
		cls.methods.push_back({"setAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"isAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"getX", "instance", "()", 1});
		cls.methods.push_back({"getY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getRight", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"getBottom", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalBounds", "instance", "()", 1});
		cls.methods.push_back({"getBoundsInParent", "instance", "()", 1});
		cls.methods.push_back({"getScreenX", "instance", "()", 1});
		cls.methods.push_back({"getScreenY", "instance", "()", 1});
		cls.methods.push_back({"getScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"getScreenBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalPoint", "instance", "(Component *, Point<int>)", 1});
		cls.methods.push_back({"getLocalArea", "instance", "()", 1});
		cls.methods.push_back({"localPointToGlobal", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"localAreaToGlobal", "instance", "()", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setTopRightPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopRightPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"setBounds", "instance", "(RelativeRectangle)", 3});
		cls.methods.push_back({"setBounds", "instance", "(String)", 4});
		cls.methods.push_back({"setBoundsRelative", "instance", "(Rectangle<float>)", 1});
		cls.methods.push_back({"setBoundsRelative", "instance", "(float, float, float, float)", 2});
		cls.methods.push_back({"setBoundsInset", "instance", "()", 1});
		cls.methods.push_back({"setBoundsToFit", "instance", "()", 1});
		cls.methods.push_back({"setCentrePosition", "instance", "()", 1});
		cls.methods.push_back({"setCentreRelative", "instance", "()", 1});
		cls.methods.push_back({"centreWithSize", "instance", "()", 1});
		cls.methods.push_back({"setTransform", "instance", "()", 1});
		cls.methods.push_back({"getTransform", "instance", "()", 1});
		cls.methods.push_back({"isTransformed", "instance", "()", 1});
		cls.methods.push_back({"proportionOfWidth", "instance", "()", 1});
		cls.methods.push_back({"proportionOfHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentWidth", "instance", "()", 1});
		cls.methods.push_back({"getParentHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentMonitorArea", "instance", "()", 1});
		cls.methods.push_back({"getNumChildComponents", "instance", "()", 1});
		cls.methods.push_back({"getChildComponent", "instance", "()", 1});
		cls.methods.push_back({"getIndexOfChildComponent", "instance", "()", 1});
		cls.methods.push_back({"findChildWithID", "instance", "()", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addChildAndSetID", "instance", "()", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(Component *)", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(int)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildren", "instance", "()", 1});
		cls.methods.push_back({"getParentComponent", "instance", "()", 1});
		cls.methods.push_back({"getTopLevelComponent", "instance", "()", 1});
		cls.methods.push_back({"isParentOf", "instance", "()", 1});
		cls.methods.push_back({"parentHierarchyChanged", "instance", "()", 1});
		cls.methods.push_back({"childrenChanged", "instance", "()", 1});
		cls.methods.push_back({"hitTest", "instance", "()", 1});
		cls.methods.push_back({"setInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"getInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- CriticalSection ---
	{
		ApiClass cls;
		cls.name = "CriticalSection";
		cls.methods.push_back({"enter", "instance", "()", 1});
		cls.methods.push_back({"tryEnter", "instance", "()", 1});
		cls.methods.push_back({"exit", "instance", "()", 1});
		cls.methods.push_back({"isLocked", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrCustomComponent ---
	{
		ApiClass cls;
		cls.name = "CtrlrCustomComponent";
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"getSourceComponent", "instance", "()", 1});
		cls.methods.push_back({"getLocalPositionX", "instance", "()", 1});
		cls.methods.push_back({"getLocalPositionY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getCanvas", "instance", "()", 1});
		cls.methods.push_back({"getOwner", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrLuaBigInteger ---
	{
		ApiClass cls;
		cls.name = "CtrlrLuaBigInteger";
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clearBit", "instance", "()", 1});
		cls.methods.push_back({"clearRange", "instance", "()", 1});
		cls.methods.push_back({"setBit", "instance", "()", 1});
		cls.methods.push_back({"getBit", "instance", "()", 1});
		cls.methods.push_back({"setRange", "instance", "()", 1});
		cls.methods.push_back({"getBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"setBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"shiftBits", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrLuaMultiTimer ---
	{
		ApiClass cls;
		cls.name = "CtrlrLuaMultiTimer";
		cls.methods.push_back({"setCallback", "instance", "()", 1});
		cls.methods.push_back({"startTimer", "instance", "()", 1});
		cls.methods.push_back({"isRegistered", "instance", "()", 1});
		cls.methods.push_back({"stopTimer", "instance", "()", 1});
		cls.methods.push_back({"isTimerRunning", "instance", "()", 1});
		cls.methods.push_back({"getTimerInterval", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrLuaObjectWrapper ---
	{
		ApiClass cls;
		cls.name = "CtrlrLuaObjectWrapper";
		cls.methods.push_back({"getObject", "instance", "()", 1});
        classMap[cls.name] = cls;
	}

	// --- CtrlrLuaUtils ---
	{
		ApiClass cls;
		cls.name = "CtrlrLuaUtils";
		cls.staticMethods.push_back({"unpackDsiData", "static", "()", 1});
		cls.staticMethods.push_back({"packDsiData", "static", "()", 1});
		cls.staticMethods.push_back({"warnWindow", "static", "()", 1});
		cls.staticMethods.push_back({"infoWindow", "static", "()", 1});
		cls.staticMethods.push_back({"questionWindow", "static", "()", 1});
		cls.staticMethods.push_back({"questionWindowAsync", "static", "()", 1});
		cls.staticMethods.push_back({"openFileWindow", "static", "()", 1});
		cls.staticMethods.push_back({"openMultipleFilesWindow", "static", "()", 1});
		cls.staticMethods.push_back({"saveFileWindow", "static", "()", 1});
		cls.staticMethods.push_back({"getDirectoryWindow", "static", "()", 1});
		cls.staticMethods.push_back({"askForTextInputWindow", "static", "()", 1});
		cls.staticMethods.push_back({"askForTextInputWindowAsync", "static", "()", 1});
		cls.staticMethods.push_back({"getMidiInputDevices", "static", "()", 1});
		cls.staticMethods.push_back({"getMidiOutputDevices", "static", "()", 1});
		cls.staticMethods.push_back({"getVersionMajor", "static", "()", 1});
		cls.staticMethods.push_back({"getVersionMinor", "static", "()", 1});
		cls.staticMethods.push_back({"getVersionRevision", "static", "()", 1});
		cls.staticMethods.push_back({"getVersionString", "static", "()", 1});
		cls.staticMethods.push_back({"getPi", "static", "()", 1});
		cls.staticMethods.push_back({"get16bitSigned", "static", "()", 1});
		cls.staticMethods.push_back({"get8bitSigned", "static", "()", 1});
		cls.staticMethods.push_back({"base64_encode", "static", "()", 1});
		cls.staticMethods.push_back({"base64_decode", "static", "()", 1});
		cls.staticMethods.push_back({"colourPicker", "static", "()", 1});
		cls.staticMethods.push_back({"colorPicker", "static", "()", 1});
		cls.staticMethods.push_back({"colourSelector", "static", "()", 1});
		cls.staticMethods.push_back({"colorSelector", "static", "()", 1});
		cls.staticMethods.push_back({"colourPicker", "static", "()", 2});
		cls.staticMethods.push_back({"colorPicker", "static", "()", 2});
		cls.staticMethods.push_back({"colourSelector", "static", "()", 2});
		cls.staticMethods.push_back({"colorSelector", "static", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- CtrlrMIDIDeviceManager ---
	{
		ApiClass cls;
		cls.name = "CtrlrMIDIDeviceManager";
		cls.methods.push_back({"getNumDevices", "instance", "()", 1});
		cls.methods.push_back({"getDeviceName", "instance", "()", 1});
		cls.methods.push_back({"isDeviceOpened", "instance", "()", 1});
		cls.methods.push_back({"getDeviceByIndex", "instance", "()", 1});
		cls.methods.push_back({"getDeviceByName", "instance", "()", 1});
		cls.methods.push_back({"getManagedDevices", "instance", "()", 1});
		cls.methods.push_back({"refreshDevices", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrModulator ---
	{
		ApiClass cls;
		cls.name = "CtrlrModulator";
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getValueInt", "instance", "()", 1});
		cls.methods.push_back({"setValue", "instance", "(int, bool)", 1});
		cls.methods.push_back({"setValue", "instance", "(int, bool, bool)", 2});
		cls.methods.push_back({"setValueMapped", "instance", "()", 1});
		cls.methods.push_back({"setValueMapped", "instance", "()", 2});
		cls.methods.push_back({"setValueNonMapped", "instance", "()", 1});
		cls.methods.push_back({"getVstIndex", "instance", "()", 1});
		cls.methods.push_back({"getValueMapped", "instance", "()", 1});
		cls.methods.push_back({"getValueNonMapped", "instance", "()", 1});
		cls.methods.push_back({"getModulatorValue", "instance", "()", 1});
		cls.methods.push_back({"getMaxModulatorValue", "instance", "()", 1});
		cls.methods.push_back({"getMinModulatorValue", "instance", "()", 1});
		cls.methods.push_back({"getMaxMapped", "instance", "()", 1});
		cls.methods.push_back({"getMaxNonMapped", "instance", "()", 1});
		cls.methods.push_back({"getMinMapped", "instance", "()", 1});
		cls.methods.push_back({"getMinNonMapped", "instance", "()", 1});
		cls.methods.push_back({"getValueMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getValueNonMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getModulatorValueInt", "instance", "()", 1});
		cls.methods.push_back({"getMaxModulatorValueInt", "instance", "()", 1});
		cls.methods.push_back({"getMinModulatorValueInt", "instance", "()", 1});
		cls.methods.push_back({"getMaxMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getMaxNonMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getMinMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getMinNonMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getComponent", "instance", "()", 1});
		cls.methods.push_back({"getRestoreState", "instance", "()", 1});
		cls.methods.push_back({"isRestoring", "instance", "()", 1});
		cls.methods.push_back({"setRestoreState", "instance", "()", 1});
		cls.methods.push_back({"getMidiMessage", "instance", "()", 1});
		cls.methods.push_back({"getMidiMessage", "instance", "()", 2});
		cls.methods.push_back({"getName", "instance", "()", 1});
		cls.methods.push_back({"setModulatorValue", "instance", "()", 1});
		cls.methods.push_back({"getLuaName", "instance", "()", 1});
		cls.methods.push_back({"getModulatorName", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrNative ---
	{
		ApiClass cls;
		cls.name = "CtrlrNative";
		cls.methods.push_back({"sendKeyPressEvent", "instance", "()", 1});
		cls.methods.push_back({"sendKeyPressEvent", "instance", "(KeyPress)", 2});
		cls.staticMethods.push_back({"getNativeObject", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrPanel ---
	{
		ApiClass cls;
		cls.name = "CtrlrPanel";
		cls.methods.push_back({"getModulatorByName", "instance", "()", 1});
		cls.methods.push_back({"getModulator", "instance", "(String)", 1});
		cls.methods.push_back({"getModulatorByIndex", "instance", "()", 1});
		cls.methods.push_back({"getNumModulators", "instance", "()", 1});
		cls.methods.push_back({"sendMidiMessageNow", "instance", "(CtrlrMidiMessage)", 1});
		cls.methods.push_back({"sendMidiMessageNow", "instance", "()", 2});
		cls.methods.push_back({"sendMidi", "instance", "()", 1});
		cls.methods.push_back({"sendMidi", "instance", "(MidiMessage, double)", 2});
		cls.methods.push_back({"sendMidi", "instance", "(MidiBuffer, double)", 3});
		cls.methods.push_back({"getPanelEditor", "instance", "()", 1});
		cls.methods.push_back({"isLoading", "instance", "()", 1});
		cls.methods.push_back({"getRestoreState", "instance", "()", 1});
		cls.methods.push_back({"getBootstrapState", "instance", "()", 1});
		cls.methods.push_back({"isRestoring", "instance", "()", 1});
		cls.methods.push_back({"setRestoreState", "instance", "()", 1});
		cls.methods.push_back({"setProgramState", "instance", "()", 1});
		cls.methods.push_back({"getProgramState", "instance", "()", 1});
		cls.methods.push_back({"getComponent", "instance", "()", 1});
		cls.methods.push_back({"getGlobalVariable", "instance", "()", 1});
		cls.methods.push_back({"setGlobalVariable", "instance", "()", 1});
		cls.methods.push_back({"getCanvas", "instance", "()", 1});
		cls.methods.push_back({"getWaveformComponent", "instance", "()", 1});
		cls.methods.push_back({"getWaveform", "instance", "()", 1});
		cls.methods.push_back({"getLabelComponent", "instance", "()", 1});
		cls.methods.push_back({"getLabel", "instance", "()", 1});
		cls.methods.push_back({"getLCDLabelComponent", "instance", "()", 1});
		cls.methods.push_back({"getLCDLabel", "instance", "()", 1});
		cls.methods.push_back({"getToggleButtonComponent", "instance", "()", 1});
		cls.methods.push_back({"getToggleButton", "instance", "()", 1});
		cls.methods.push_back({"getImageButtonComponent", "instance", "()", 1});
		cls.methods.push_back({"getImageButton", "instance", "()", 1});
		cls.methods.push_back({"getButtonComponent", "instance", "()", 1});
		cls.methods.push_back({"getButton", "instance", "()", 1});
		cls.methods.push_back({"getComboComponent", "instance", "()", 1});
		cls.methods.push_back({"getCombo", "instance", "()", 1});
		cls.methods.push_back({"isWaylandSession", "instance", "()", 1});
		cls.methods.push_back({"getListBoxComponent", "instance", "()", 1});
		cls.methods.push_back({"getListBox", "instance", "()", 1});
		cls.methods.push_back({"getFileListBoxComponent", "instance", "()", 1});
		cls.methods.push_back({"getFileListBox", "instance", "()", 1});
		cls.methods.push_back({"getSliderComponent", "instance", "()", 1});
		cls.methods.push_back({"getSlider", "instance", "()", 1});
		cls.methods.push_back({"getFixedImageSliderComponent", "instance", "()", 1});
		cls.methods.push_back({"getFixedImageSlider", "instance", "()", 1});
		cls.methods.push_back({"getFixedSliderComponent", "instance", "()", 1});
		cls.methods.push_back({"getFixedSlider", "instance", "()", 1});
		cls.methods.push_back({"getImageSliderComponent", "instance", "()", 1});
		cls.methods.push_back({"getImageSlider", "instance", "()", 1});
		cls.methods.push_back({"savePatchToJSON", "instance", "()", 1});
		cls.methods.push_back({"loadPatchFromJSON", "instance", "()", 1});
		cls.methods.push_back({"getModulatorWithProperty", "instance", "(String, int)", 1});
		cls.methods.push_back({"getModulatorWithProperty", "instance", "(String, String)", 2});
		cls.methods.push_back({"getModulatorsWithProperty", "instance", "()", 1});
		cls.methods.push_back({"getModulatorsWildcard", "instance", "(String, bool)", 1});
		cls.methods.push_back({"getModulatorsWildcard", "instance", "(String, String, bool)", 2});
		cls.methods.push_back({"getInputComparator", "instance", "()", 1});
		cls.methods.push_back({"getModulatorValuesAsData", "instance", "(String, CtrlrByteEncoding, int, bool)", 1});
		cls.methods.push_back(
			{"getModulatorValuesAsData", "instance", "(ValueTree, String, CtrlrByteEncoding, int, bool)", 2});
		cls.methods.push_back(
			{"getModulatorValuesAsData", "instance", "(String, CtrlrByteEncoding, int, int, int, bool)", 3});
		cls.methods.push_back({"setModulatorValuesFromData", "instance", "()", 1});
		cls.methods.push_back({"dumpDebugData", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrPanelEditor ---
	{
		ApiClass cls;
		cls.name = "CtrlrPanelEditor";
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getCanvas", "instance", "()", 1});
		cls.methods.push_back({"getOwner", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrPanelResource ---
	{
		ApiClass cls;
		cls.name = "CtrlrPanelResource";
		cls.methods.push_back({"asImage", "instance", "()", 1});
		cls.methods.push_back({"asText", "instance", "()", 1});
		cls.methods.push_back({"asFont", "instance", "()", 1});
		cls.methods.push_back({"asXml", "instance", "()", 1});
		cls.methods.push_back({"asAudioFormat", "instance", "()", 1});
		cls.methods.push_back({"asData", "instance", "()", 1});
		cls.methods.push_back({"getName", "instance", "()", 1});
		cls.methods.push_back({"getSize", "instance", "()", 1});
		cls.methods.push_back({"getSizeDouble", "instance", "()", 1});
		cls.methods.push_back({"getHashCode", "instance", "()", 1});
		cls.methods.push_back({"load", "instance", "()", 1});
		cls.methods.push_back({"loadIfNeeded", "instance", "()", 1});
		cls.methods.push_back({"getType", "instance", "()", 1});
		cls.methods.push_back({"getTypeDescription", "instance", "()", 1});
		cls.methods.push_back({"getFile", "instance", "()", 1});
		cls.methods.push_back({"createInputStream", "instance", "()", 1});
		cls.methods.push_back({"asGzipText", "instance", "()", 1});
		cls.methods.push_back({"getResource", "instance", "()", 1});
		cls.methods.push_back({"getResource", "instance", "()", 2});
		cls.methods.push_back({"getResource", "instance", "()", 3});
		cls.methods.push_back({"getResource", "instance", "(String)", 4});
		cls.methods.push_back({"getNumResources", "instance", "()", 1});
		cls.methods.push_back({"getResourceIndex", "instance", "()", 1});
		cls.methods.push_back({"getResourceAsImage", "instance", "(String)", 1});
		cls.methods.push_back({"getResourceAsImage", "instance", "(String, int, int)", 2});
		cls.methods.push_back({"getResourceAsFont", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrPanelResourceManager ---
	{
		ApiClass cls;
		cls.name = "CtrlrPanelResourceManager";
		cls.methods.push_back({"getResource", "instance", "()", 1});
		cls.methods.push_back({"getResource", "instance", "()", 2});
		cls.methods.push_back({"getResource", "instance", "()", 3});
		cls.methods.push_back({"getResource", "instance", "()", 4});
		cls.methods.push_back({"getNumResources", "instance", "()", 1});
		cls.methods.push_back({"getResourceIndex", "instance", "()", 1});
		cls.methods.push_back({"getResourceAsImage", "instance", "(String)", 1});
		cls.methods.push_back({"getResourceAsImage", "instance", "(String, int, int)", 2});
		cls.methods.push_back({"getResourceAsFont", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- CtrlrTabsComponent ---
	{
		ApiClass cls;
		cls.name = "CtrlrTabsComponent";
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- DragAndDropSourceDetails ---
	{
		ApiClass cls;
		cls.name = "DragAndDropSourceDetails";
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"getSourceComponent", "instance", "()", 1});
		cls.methods.push_back({"getLocalPositionX", "instance", "()", 1});
		cls.methods.push_back({"getLocalPositionY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getCanvas", "instance", "()", 1});
		cls.methods.push_back({"getOwner", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Drawable ---
	{
		ApiClass cls;
		cls.name = "Drawable";
		cls.methods.push_back({"createCopy", "instance", "()", 1});
		cls.methods.push_back({"draw", "instance", "()", 1});
		cls.methods.push_back({"drawAt", "instance", "()", 1});
		cls.methods.push_back({"drawWithin", "instance", "()", 1});
		cls.methods.push_back({"setOriginWithOriginalSize", "instance", "()", 1});
		cls.methods.push_back({"setTransformToFit", "instance", "()", 1});
		cls.methods.push_back({"getParent", "instance", "()", 1});
		cls.methods.push_back({"createFromImageFile", "instance", "()", 1});
		cls.methods.push_back({"getDrawableBounds", "instance", "()", 1});
		cls.staticMethods.push_back({"createFromImageData", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageDataStream", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageFile", "static", "()", 1});
		cls.staticMethods.push_back({"createFromSVG", "static", "()", 1});
		cls.staticMethods.push_back({"toDrawableComposite", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- DropShadow ---
	{
		ApiClass cls;
		cls.name = "DropShadow";
		cls.methods.push_back({"drawForImage", "instance", "()", 1});
		cls.methods.push_back({"drawForPath", "instance", "()", 1});
		cls.methods.push_back({"drawForRectangle", "instance", "()", 1});
		cls.methods.push_back({"setOwner", "instance", "()", 1});
		cls.methods.push_back({"setName", "instance", "()", 1});
		cls.methods.push_back({"getComponentID", "instance", "()", 1});
		cls.methods.push_back({"setComponentID", "instance", "()", 1});
		cls.methods.push_back({"setVisible", "instance", "()", 1});
		cls.methods.push_back({"isVisible", "instance", "()", 1});
		cls.methods.push_back({"visibilityChanged", "instance", "()", 1});
		cls.methods.push_back({"isShowing", "instance", "()", 1});
		cls.methods.push_back({"addToDesktop", "instance", "()", 1});
		cls.methods.push_back({"removeFromDesktop", "instance", "()", 1});
		cls.methods.push_back({"isOnDesktop", "instance", "()", 1});
		cls.methods.push_back({"getPeer", "instance", "()", 1});
		cls.methods.push_back({"userTriedToCloseWindow", "instance", "()", 1});
		cls.methods.push_back({"minimisationStateChanged", "instance", "()", 1});
		cls.methods.push_back({"toFront", "instance", "()", 1});
		cls.methods.push_back({"toBack", "instance", "()", 1});
		cls.methods.push_back({"toBehind", "instance", "()", 1});
		cls.methods.push_back({"setAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"isAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"getX", "instance", "()", 1});
		cls.methods.push_back({"getY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getRight", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"getBottom", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalBounds", "instance", "()", 1});
		cls.methods.push_back({"getBoundsInParent", "instance", "()", 1});
		cls.methods.push_back({"getScreenX", "instance", "()", 1});
		cls.methods.push_back({"getScreenY", "instance", "()", 1});
		cls.methods.push_back({"getScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"getScreenBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalPoint", "instance", "(Component *, Point<int>)", 1});
		cls.methods.push_back({"getLocalArea", "instance", "()", 1});
		cls.methods.push_back({"localPointToGlobal", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"localAreaToGlobal", "instance", "()", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setTopRightPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopRightPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"setBounds", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"setBounds", "instance", "(RelativeRectangle)", 3});
		cls.methods.push_back({"setBounds", "instance", "(String)", 4});
		cls.methods.push_back({"setBoundsRelative", "instance", "(Rectangle<float>)", 1});
		cls.methods.push_back({"setBoundsRelative", "instance", "(float, float, float, float)", 2});
		cls.methods.push_back({"setBoundsInset", "instance", "()", 1});
		cls.methods.push_back({"setBoundsToFit", "instance", "()", 1});
		cls.methods.push_back({"setCentrePosition", "instance", "()", 1});
		cls.methods.push_back({"setCentreRelative", "instance", "()", 1});
		cls.methods.push_back({"centreWithSize", "instance", "()", 1});
		cls.methods.push_back({"setTransform", "instance", "()", 1});
		cls.methods.push_back({"getTransform", "instance", "()", 1});
		cls.methods.push_back({"isTransformed", "instance", "()", 1});
		cls.methods.push_back({"proportionOfWidth", "instance", "()", 1});
		cls.methods.push_back({"proportionOfHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentWidth", "instance", "()", 1});
		cls.methods.push_back({"getParentHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentMonitorArea", "instance", "()", 1});
		cls.methods.push_back({"getNumChildComponents", "instance", "()", 1});
		cls.methods.push_back({"getChildComponent", "instance", "()", 1});
		cls.methods.push_back({"getIndexOfChildComponent", "instance", "()", 1});
		cls.methods.push_back({"findChildWithID", "instance", "()", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addChildAndSetID", "instance", "()", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(Component *)", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(int)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildren", "instance", "()", 1});
		cls.methods.push_back({"getParentComponent", "instance", "()", 1});
		cls.methods.push_back({"getTopLevelComponent", "instance", "()", 1});
		cls.methods.push_back({"isParentOf", "instance", "()", 1});
		cls.methods.push_back({"parentHierarchyChanged", "instance", "()", 1});
		cls.methods.push_back({"childrenChanged", "instance", "()", 1});
		cls.methods.push_back({"hitTest", "instance", "()", 1});
		cls.methods.push_back({"setInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"getInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- DropShadower ---
	{
		ApiClass cls;
		cls.name = "DropShadower";
		cls.methods.push_back({"setOwner", "instance", "()", 1});
		cls.methods.push_back({"setName", "instance", "()", 1});
		cls.methods.push_back({"getComponentID", "instance", "()", 1});
		cls.methods.push_back({"setComponentID", "instance", "()", 1});
		cls.methods.push_back({"setVisible", "instance", "()", 1});
		cls.methods.push_back({"isVisible", "instance", "()", 1});
		cls.methods.push_back({"visibilityChanged", "instance", "()", 1});
		cls.methods.push_back({"isShowing", "instance", "()", 1});
		cls.methods.push_back({"addToDesktop", "instance", "()", 1});
		cls.methods.push_back({"removeFromDesktop", "instance", "()", 1});
		cls.methods.push_back({"isOnDesktop", "instance", "()", 1});
		cls.methods.push_back({"getPeer", "instance", "()", 1});
		cls.methods.push_back({"userTriedToCloseWindow", "instance", "()", 1});
		cls.methods.push_back({"minimisationStateChanged", "instance", "()", 1});
		cls.methods.push_back({"toFront", "instance", "()", 1});
		cls.methods.push_back({"toBack", "instance", "()", 1});
		cls.methods.push_back({"toBehind", "instance", "()", 1});
		cls.methods.push_back({"setAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"isAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"getX", "instance", "()", 1});
		cls.methods.push_back({"getY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getRight", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"getBottom", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalBounds", "instance", "()", 1});
		cls.methods.push_back({"getBoundsInParent", "instance", "()", 1});
		cls.methods.push_back({"getScreenX", "instance", "()", 1});
		cls.methods.push_back({"getScreenY", "instance", "()", 1});
		cls.methods.push_back({"getScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"getScreenBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalPoint", "instance", "(Component *, Point<int>)", 1});
		cls.methods.push_back({"getLocalArea", "instance", "()", 1});
		cls.methods.push_back({"localPointToGlobal", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"localAreaToGlobal", "instance", "()", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setTopRightPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopRightPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"setBounds", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"setBounds", "instance", "(RelativeRectangle)", 3});
		cls.methods.push_back({"setBounds", "instance", "(String)", 4});
		cls.methods.push_back({"setBoundsRelative", "instance", "(Rectangle<float>)", 1});
		cls.methods.push_back({"setBoundsRelative", "instance", "(float, float, float, float)", 2});
		cls.methods.push_back({"setBoundsInset", "instance", "()", 1});
		cls.methods.push_back({"setBoundsToFit", "instance", "()", 1});
		cls.methods.push_back({"setCentrePosition", "instance", "()", 1});
		cls.methods.push_back({"setCentreRelative", "instance", "()", 1});
		cls.methods.push_back({"centreWithSize", "instance", "()", 1});
		cls.methods.push_back({"setTransform", "instance", "()", 1});
		cls.methods.push_back({"getTransform", "instance", "()", 1});
		cls.methods.push_back({"isTransformed", "instance", "()", 1});
		cls.methods.push_back({"proportionOfWidth", "instance", "()", 1});
		cls.methods.push_back({"proportionOfHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentWidth", "instance", "()", 1});
		cls.methods.push_back({"getParentHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentMonitorArea", "instance", "()", 1});
		cls.methods.push_back({"getNumChildComponents", "instance", "()", 1});
		cls.methods.push_back({"getChildComponent", "instance", "()", 1});
		cls.methods.push_back({"getIndexOfChildComponent", "instance", "()", 1});
		cls.methods.push_back({"findChildWithID", "instance", "()", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addChildAndSetID", "instance", "()", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(Component *)", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(int)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildren", "instance", "()", 1});
		cls.methods.push_back({"getParentComponent", "instance", "()", 1});
		cls.methods.push_back({"getTopLevelComponent", "instance", "()", 1});
		cls.methods.push_back({"isParentOf", "instance", "()", 1});
		cls.methods.push_back({"parentHierarchyChanged", "instance", "()", 1});
		cls.methods.push_back({"childrenChanged", "instance", "()", 1});
		cls.methods.push_back({"hitTest", "instance", "()", 1});
		cls.methods.push_back({"setInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"getInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- Expression ---
	{
		ApiClass cls;
		cls.name = "Expression";
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"evaluate", "instance", "()", 1});
		cls.methods.push_back({"evaluate", "instance", "(Expression::Scope)", 2});
		cls.methods.push_back({"evaluate", "instance", "(Expression::Scope, String)", 3});
		cls.methods.push_back({"adjustedToGiveNewResult", "instance", "()", 1});
		cls.methods.push_back({"withRenamedSymbol", "instance", "()", 1});
		cls.methods.push_back({"referencesSymbol", "instance", "()", 1});
		cls.methods.push_back({"usesAnySymbols", "instance", "()", 1});
		cls.methods.push_back({"findReferencedSymbols", "instance", "()", 1});
		cls.methods.push_back({"getType", "instance", "()", 1});
		cls.methods.push_back({"getSymbolOrFunction", "instance", "()", 1});
		cls.methods.push_back({"getNumInputs", "instance", "()", 1});
		cls.methods.push_back({"getInput", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- File ---
	{
		ApiClass cls;
		cls.name = "File";
		cls.methods.push_back({"exists", "instance", "()", 1});
		cls.methods.push_back({"existsAsFile", "instance", "()", 1});
		cls.methods.push_back({"isDirectory", "instance", "()", 1});
		cls.methods.push_back({"isRoot", "instance", "()", 1});
		cls.methods.push_back({"getSize", "instance", "()", 1});
		cls.methods.push_back({"getFullPathName", "instance", "()", 1});
		cls.methods.push_back({"getFileName", "instance", "()", 1});
		cls.methods.push_back({"getRelativePathFrom", "instance", "()", 1});
		cls.methods.push_back({"getFileExtension", "instance", "()", 1});
		cls.methods.push_back({"hasFileExtension", "instance", "()", 1});
		cls.methods.push_back({"withFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getFileNameWithoutExtension", "instance", "()", 1});
		cls.methods.push_back({"hashCode", "instance", "()", 1});
		cls.methods.push_back({"hashCode64", "instance", "()", 1});
		cls.methods.push_back({"getChildFile", "instance", "()", 1});
		cls.methods.push_back({"getSiblingFile", "instance", "()", 1});
		cls.methods.push_back({"getParentDirectory", "instance", "()", 1});
		cls.methods.push_back({"isAChildOf", "instance", "()", 1});
		cls.methods.push_back({"getNonexistentChildFile", "instance", "()", 1});
		cls.methods.push_back({"getNonexistentSibling", "instance", "()", 1});
		cls.methods.push_back({"hasWriteAccess", "instance", "()", 1});
		cls.methods.push_back({"hasReadAccess", "instance", "()", 1});
		cls.methods.push_back({"setReadOnly", "instance", "()", 1});
		cls.methods.push_back({"isHidden", "instance", "()", 1});
		cls.methods.push_back({"getFileIdentifier", "instance", "()", 1});
		cls.methods.push_back({"getLinkedTarget", "instance", "()", 1});
		cls.methods.push_back({"isHidden", "instance", "()", 2});
		cls.methods.push_back({"getLastModificationTime", "instance", "()", 1});
		cls.methods.push_back({"getLastAccessTime", "instance", "()", 1});
		cls.methods.push_back({"getCreationTime", "instance", "()", 1});
		cls.methods.push_back({"setLastModificationTime", "instance", "()", 1});
		cls.methods.push_back({"setLastAccessTime", "instance", "()", 1});
		cls.methods.push_back({"setCreationTime", "instance", "()", 1});
		cls.methods.push_back({"getVersion", "instance", "()", 1});
		cls.methods.push_back({"create", "instance", "()", 1});
		cls.methods.push_back({"createDirectory", "instance", "()", 1});
		cls.methods.push_back({"deleteFile", "instance", "()", 1});
		cls.methods.push_back({"deleteRecursively", "instance", "()", 1});
		cls.methods.push_back({"moveToTrash", "instance", "()", 1});
		cls.methods.push_back({"moveFileTo", "instance", "()", 1});
		cls.methods.push_back({"copyFileTo", "instance", "()", 1});
		cls.methods.push_back({"getNumberOfChildFiles", "instance", "()", 1});
		cls.methods.push_back({"containsSubDirectories", "instance", "()", 1});
		cls.methods.push_back({"loadFileAsString", "instance", "()", 1});
		cls.methods.push_back({"appendData", "instance", "()", 1});
		cls.methods.push_back({"replaceWithData", "instance", "()", 1});
		cls.methods.push_back({"replaceWithData", "instance", "()", 2});
		cls.methods.push_back({"appendText", "instance", "()", 1});
		cls.methods.push_back({"replaceWithText", "instance", "()", 1});
		cls.methods.push_back({"hasIdenticalContentTo", "instance", "()", 1});
		cls.methods.push_back({"getVolumeLabel", "instance", "()", 1});
		cls.methods.push_back({"getVolumeSerialNumber", "instance", "()", 1});
		cls.methods.push_back({"getBytesFreeOnVolume", "instance", "()", 1});
		cls.methods.push_back({"getVolumeTotalSize", "instance", "()", 1});
		cls.methods.push_back({"isOnCDRomDrive", "instance", "()", 1});
		cls.methods.push_back({"isOnHardDisk", "instance", "()", 1});
		cls.methods.push_back({"isOnRemovableDrive", "instance", "()", 1});
		cls.methods.push_back({"startAsProcess", "instance", "()", 1});
		cls.methods.push_back({"loadFileAsData", "instance", "()", 1});
		cls.methods.push_back({"findChildFiles", "instance", "()", 1});
		cls.methods.push_back({"revealToUser", "instance", "()", 1});
		cls.methods.push_back({"setAsCurrentWorkingDirectory", "instance", "()", 1});
		cls.methods.push_back({"isValid", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- FillType ---
	{
		ApiClass cls;
		cls.name = "FillType";
		cls.methods.push_back({"isColour", "instance", "()", 1});
		cls.methods.push_back({"isGradient", "instance", "()", 1});
		cls.methods.push_back({"isTiledImage", "instance", "()", 1});
		cls.methods.push_back({"setColour", "instance", "()", 1});
		cls.methods.push_back({"setGradient", "instance", "()", 1});
		cls.methods.push_back({"setTiledImage", "instance", "()", 1});
		cls.methods.push_back({"setOpacity", "instance", "()", 1});
		cls.methods.push_back({"getOpacity", "instance", "()", 1});
		cls.methods.push_back({"isInvisible", "instance", "()", 1});
		cls.methods.push_back({"createCopy", "instance", "()", 1});
		cls.methods.push_back({"draw", "instance", "()", 1});
		cls.methods.push_back({"drawAt", "instance", "()", 1});
		cls.methods.push_back({"drawWithin", "instance", "()", 1});
		cls.methods.push_back({"setOriginWithOriginalSize", "instance", "()", 1});
		cls.methods.push_back({"setTransformToFit", "instance", "()", 1});
		cls.methods.push_back({"getParent", "instance", "()", 1});
		cls.methods.push_back({"createFromImageFile", "instance", "()", 1});
		cls.methods.push_back({"getDrawableBounds", "instance", "()", 1});
		cls.staticMethods.push_back({"createFromImageData", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageDataStream", "static", "()", 1});
		cls.staticMethods.push_back({"createFromImageFile", "static", "()", 1});
		cls.staticMethods.push_back({"createFromSVG", "static", "()", 1});
		cls.staticMethods.push_back({"toDrawableComposite", "static", "()", 1});
		cls.staticMethods.push_back({"setBoundingBox", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		cls.staticMethods.push_back({"resetBoundingBoxToContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"getContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"setContentArea", "static", "()", 1});
		cls.staticMethods.push_back({"resetContentAreaAndBoundingBoxToFitChildren", "static", "()", 1});
		cls.staticMethods.push_back({"createCopy", "static", "()", 1});
		cls.staticMethods.push_back({"getDrawableBounds", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- FlacAudioFormat ---
	{
		ApiClass cls;
		cls.name = "FlacAudioFormat";
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"createWriterFor", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 2});
		cls.methods.push_back({"canDoStereo", "instance", "()", 2});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"isCompressed", "instance", "()", 2});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 2});
		cls.methods.push_back({"canDoMono", "instance", "()", 3});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 2});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Font ---
	{
		ApiClass cls;
		cls.name = "Font";
		cls.methods.push_back({"setTypefaceName", "instance", "()", 1});
		cls.methods.push_back({"getTypefaceName", "instance", "()", 1});
		cls.methods.push_back({"getTypefaceStyle", "instance", "()", 1});
		cls.methods.push_back({"setTypefaceStyle", "instance", "()", 1});
		cls.methods.push_back({"withTypefaceStyle", "instance", "()", 1});
		cls.methods.push_back({"getAvailableStyles", "instance", "()", 1});
		cls.methods.push_back({"withHeight", "instance", "()", 1});
		cls.methods.push_back({"withPointHeight", "instance", "()", 1});
		cls.methods.push_back({"setHeight", "instance", "()", 1});
		cls.methods.push_back({"setHeightWithoutChangingWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getHeightInPoints", "instance", "()", 1});
		cls.methods.push_back({"getAscent", "instance", "()", 1});
		cls.methods.push_back({"getAscentInPoints", "instance", "()", 1});
		cls.methods.push_back({"getDescent", "instance", "()", 1});
		cls.methods.push_back({"getDescentInPoints", "instance", "()", 1});
		cls.methods.push_back({"getStyleFlags", "instance", "()", 1});
		cls.methods.push_back({"withStyle", "instance", "()", 1});
		cls.methods.push_back({"setStyleFlags", "instance", "()", 1});
		cls.methods.push_back({"setBold", "instance", "()", 1});
		cls.methods.push_back({"boldened", "instance", "()", 1});
		cls.methods.push_back({"isBold", "instance", "()", 1});
		cls.methods.push_back({"setItalic", "instance", "()", 1});
		cls.methods.push_back({"italicised", "instance", "()", 1});
		cls.methods.push_back({"setUnderline", "instance", "()", 1});
		cls.methods.push_back({"isUnderlined", "instance", "()", 1});
		cls.methods.push_back({"getHorizontalScale", "instance", "()", 1});
		cls.methods.push_back({"setHorizontalScale", "instance", "()", 1});
		cls.methods.push_back({"getExtraKerningFactor", "instance", "()", 1});
		cls.methods.push_back({"withExtraKerningFactor", "instance", "()", 1});
		cls.methods.push_back({"setExtraKerningFactor", "instance", "()", 1});
		cls.methods.push_back({"setSizeAndStyle", "instance", "(float, int, float, float)", 1});
		cls.methods.push_back({"setSizeAndStyle", "instance", "(float, String, float, float)", 2});
		cls.methods.push_back({"getStringWidth", "instance", "()", 1});
		cls.methods.push_back({"getStringWidthFloat", "instance", "()", 1});
		cls.methods.push_back({"getGlyphPositions", "instance", "()", 1});
		cls.methods.push_back({"getTypeface", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.staticMethods.push_back({"getDefaultSansSerifFontName", "static", "()", 1});
		cls.staticMethods.push_back({"getDefaultSerifFontName", "static", "()", 1});
		cls.staticMethods.push_back({"getDefaultMonospacedFontName ", "static", "()", 1});
		cls.staticMethods.push_back({"getDefaultStyle", "static", "()", 1});
		cls.staticMethods.push_back({"getDefaultTypefaceForFont", "static", "()", 1});
		cls.staticMethods.push_back({"findAllTypefaceNames", "static", "()", 1});
		cls.staticMethods.push_back({"findAllTypefaceStyles", "static", "()", 1});
		cls.staticMethods.push_back({"getFallbackFontName", "static", "()", 1});
		cls.staticMethods.push_back({"setFallbackFontName", "static", "()", 1});
		cls.staticMethods.push_back({"getFallbackFontStyle", "static", "()", 1});
		cls.staticMethods.push_back({"setFallbackFontStyle", "static", "()", 1});
		cls.staticMethods.push_back({"fromString", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- GZIPDecompressorInputStream ---
	{
		ApiClass cls;
		cls.name = "GZIPDecompressorInputStream";
		cls.staticMethods.push_back({"create", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- GlyphArrangement ---
	{
		ApiClass cls;
		cls.name = "GlyphArrangement";
		cls.methods.push_back({"getNumGlyphs", "instance", "()", 1});
		cls.methods.push_back({"getGlyph", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"addLineOfText", "instance", "()", 1});
		cls.methods.push_back({"addCurtailedLineOfText", "instance", "()", 1});
		cls.methods.push_back({"addJustifiedText", "instance", "()", 1});
		cls.methods.push_back({"addFittedText", "instance", "()", 1});
		cls.methods.push_back({"addGlyphArrangement", "instance", "()", 1});
		cls.methods.push_back({"addGlyph", "instance", "()", 1});
		cls.methods.push_back({"draw", "instance", "(Graphics)", 1});
		cls.methods.push_back({"draw", "instance", "(Graphics, AffineTransform)", 2});
		cls.methods.push_back({"createPath", "instance", "()", 1});
		cls.methods.push_back({"findGlyphIndexAt", "instance", "()", 1});
		cls.methods.push_back({"getBoundingBox", "instance", "()", 1});
		cls.methods.push_back({"moveRangeOfGlyphs", "instance", "()", 1});
		cls.methods.push_back({"removeRangeOfGlyphs", "instance", "()", 1});
		cls.methods.push_back({"stretchRangeOfGlyphs", "instance", "()", 1});
		cls.methods.push_back({"justifyGlyphs", "instance", "()", 1});
		cls.methods.push_back({"drawFittedText", "instance", "()", 1});
		cls.methods.push_back({"drawFittedText", "instance", "()", 2});
		cls.methods.push_back({"drawFittedText", "instance", "()", 3});
		cls.methods.push_back({"drawFittedText", "instance", "()", 4});
		cls.methods.push_back({"setColour", "instance", "()", 1});
		cls.methods.push_back({"setOpacity", "instance", "()", 1});
		cls.methods.push_back({"setGradientFill", "instance", "()", 1});
		cls.methods.push_back({"setTiledImageFill", "instance", "()", 1});
		cls.methods.push_back({"setFillType", "instance", "()", 1});
		cls.methods.push_back({"setFont", "instance", "()", 1});
		cls.methods.push_back({"setFont", "instance", "()", 2});
		cls.methods.push_back({"getCurrentFont", "instance", "()", 1});
		cls.methods.push_back({"drawSingleLineText", "instance", "()", 1});
		cls.methods.push_back({"drawMultiLineText", "instance", "()", 1});
		cls.methods.push_back({"drawText", "instance", "(String, int, int, int, int, Justification, bool)", 1});
		cls.methods.push_back({"drawText", "instance", "(String, Rectangle<int>, Justification, bool)", 2});
		cls.methods.push_back({"drawText", "instance", "(String, Rectangle<float>, Justification, bool)", 3});
		cls.methods.push_back({"fillAll", "instance", "()", 1});
		cls.methods.push_back({"fillAll", "instance", "()", 2});
		cls.methods.push_back({"fillRect", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"fillRect", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"fillRoundedRectangle", "instance", "(float, float, float, float, float)", 1});
		cls.methods.push_back({"fillRoundedRectangle", "instance", "(Rectangle<float>, float)", 2});
		cls.methods.push_back({"fillCheckerBoard", "instance", "()", 1});
		cls.methods.push_back({"drawRect", "instance", "(int, int, int, int, int)", 1});
		cls.methods.push_back({"drawRect", "instance", "(Rectangle<int>, int)", 2});
		cls.methods.push_back({"drawRoundedRectangle", "instance", "(float, float, float, float, float, float)", 1});
		cls.methods.push_back({"drawRoundedRectangle", "instance", "(Rectangle<float>, float, float)", 2});
		cls.methods.push_back({"setPixel", "instance", "()", 1});
		cls.methods.push_back({"fillEllipse", "instance", "()", 1});
		cls.methods.push_back({"fillEllipse", "instance", "(Rectangle<float>)", 2});
		cls.methods.push_back({"drawEllipse", "instance", "(float, float, float, float, float)", 1});
		cls.methods.push_back({"drawEllipse", "instance", "(Rectangle<float>, float)", 2});
		cls.methods.push_back({"drawLine", "instance", "(float, float, float, float)", 1});
		cls.methods.push_back({"drawLine", "instance", "(float, float, float, float, float)", 2});
		cls.methods.push_back({"drawLine", "instance", "(Line<float>)", 3});
		cls.methods.push_back({"drawLine", "instance", "(Line<float>, float)", 4});
		cls.methods.push_back({"drawDashedLine", "instance", "(Line<float>, float *, int, float, int)", 1});
		cls.methods.push_back({"drawVerticalLine", "instance", "(int, float, float)", 1});
		cls.methods.push_back({"drawHorizontalLine", "instance", "(int, float, float)", 1});
		cls.methods.push_back({"fillPath", "instance", "(Path, AffineTransform)", 1});
		cls.methods.push_back({"fillPath", "instance", "(Path)", 2});
		cls.methods.push_back({"strokePath", "instance", "(Path, PathStrokeType, AffineTransform)", 1});
		cls.methods.push_back({"drawArrow", "instance", "()", 1});
		cls.methods.push_back({"setImageResamplingQuality", "instance", "()", 1});
		cls.methods.push_back({"drawImageAt", "instance", "()", 1});
		cls.methods.push_back({"drawImage", "instance", "()", 1});
		cls.methods.push_back({"drawImage", "instance", "(Image, Rectangle<float>, RectanglePlacement, bool)", 2});
		cls.methods.push_back({"drawImageTransformed", "instance", "()", 1});
		cls.methods.push_back({"drawImageWithin", "instance", "()", 1});
		cls.methods.push_back({"getClipBounds", "instance", "()", 1});
		cls.methods.push_back({"clipRegionIntersects", "instance", "()", 1});
		cls.methods.push_back({"reduceClipRegion", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"reduceClipRegion", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"reduceClipRegion", "instance", "(RectangleList<int>)", 3});
		cls.methods.push_back({"reduceClipRegion", "instance", "(Path, AffineTransform)", 4});
		cls.methods.push_back({"reduceClipRegion", "instance", "(Image, AffineTransform)", 5});
		cls.methods.push_back({"excludeClipRegion", "instance", "(Rectangle<int>)", 1});
		cls.methods.push_back({"isClipEmpty", "instance", "()", 1});
		cls.methods.push_back({"saveState", "instance", "()", 1});
		cls.methods.push_back({"restoreState", "instance", "()", 1});
		cls.methods.push_back({"beginTransparencyLayer", "instance", "()", 1});
		cls.methods.push_back({"endTransparencyLayer", "instance", "()", 1});
		cls.methods.push_back({"setOrigin", "instance", "(int, int)", 1});
		cls.methods.push_back({"setOrigin", "instance", "()", 2});
		cls.methods.push_back({"addTransform", "instance", "()", 1});
		cls.methods.push_back({"resetToDefaultState", "instance", "()", 1});
		cls.methods.push_back({"isVectorDevice", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- GlyphArrangementOptions ---
	{
		ApiClass cls;
		cls.name = "GlyphArrangementOptions";
		cls.methods.push_back({"drawFittedText", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Graphics ---
	{
		ApiClass cls;
		cls.name = "Graphics";
		cls.methods.push_back({"drawFittedText", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- GroupComponent ---
	{
		ApiClass cls;
		cls.name = "GroupComponent";
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"getOwnedComboBox", "instance", "()", 1});
		cls.methods.push_back({"getSelectedId", "instance", "()", 1});
		cls.methods.push_back({"getSelectedItemIndex", "instance", "()", 1});
		cls.methods.push_back({"setSelectedId", "instance", "()", 1});
		cls.methods.push_back({"setSelectedItemIndex", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 2});
		cls.methods.push_back({"setText", "instance", "()", 2});
		cls.methods.push_back({"getValueMap", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Identifier ---
	{
		ApiClass cls;
		cls.name = "Identifier";
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.staticMethods.push_back({"isValidIdentifier", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ImageFileFormat ---
	{
		ApiClass cls;
		cls.name = "ImageFileFormat";
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"canUnderstand", "instance", "()", 1});
		cls.methods.push_back({"loadFrom", "instance", "(File)", 1});
		cls.methods.push_back({"getFlags", "instance", "()", 1});
		cls.methods.push_back({"testFlags", "instance", "()", 1});
		cls.methods.push_back({"getOnlyVerticalFlags", "instance", "()", 1});
		cls.methods.push_back({"getOnlyHorizontalFlags", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ImageType ---
	{
		ApiClass cls;
		cls.name = "ImageType";
		cls.methods.push_back({"create", "instance", "()", 1});
		cls.methods.push_back({"getTypeID", "instance", "()", 1});
		cls.methods.push_back({"convert", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- InputStream ---
	{
		ApiClass cls;
		cls.name = "InputStream";
		cls.methods.push_back({"readEntireStreamAsString", "instance", "()", 1});
		cls.methods.push_back({"readIntoMemoryBlock", "instance", "(MemoryBlock, ssize_t)", 1});
		cls.methods.push_back({"getTotalLength", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"setPosition", "instance", "()", 1});
		cls.methods.push_back({"isExhausted", "instance", "()", 1});
		cls.methods.push_back({"getHostDescription", "instance", "()", 1});
		cls.methods.push_back({"getHostPath", "instance", "()", 1});
		cls.methods.push_back({"getPluginLoadedAs", "instance", "()", 1});
		cls.methods.push_back({"isAbletonLive", "instance", "()", 1});
		cls.methods.push_back({"isArdour", "instance", "()", 1});
		cls.methods.push_back({"isBitwigStudio", "instance", "()", 1});
		cls.methods.push_back({"isCubase", "instance", "()", 1});
		cls.methods.push_back({"isCubaseBridged", "instance", "()", 1});
		cls.methods.push_back({"isDigitalPerformer", "instance", "()", 1});
		cls.methods.push_back({"isFruityLoops", "instance", "()", 1});
		cls.methods.push_back({"isGarageBand", "instance", "()", 1});
		cls.methods.push_back({"isLogic", "instance", "()", 1});
		cls.methods.push_back({"isMainStage", "instance", "()", 1});
		cls.methods.push_back({"isNuendo", "instance", "()", 1});
		cls.methods.push_back({"isPremiere", "instance", "()", 1});
		cls.methods.push_back({"isProTools", "instance", "()", 1});
		cls.methods.push_back({"isReason", "instance", "()", 1});
		cls.methods.push_back({"isReaper", "instance", "()", 1});
		cls.methods.push_back({"isReceptor", "instance", "()", 1});
		cls.methods.push_back({"isRenoise", "instance", "()", 1});
		cls.methods.push_back({"isSamplitude", "instance", "()", 1});
		cls.methods.push_back({"isSonar", "instance", "()", 1});
		cls.methods.push_back({"isTracktion", "instance", "()", 1});
		cls.methods.push_back({"isWaveBurner", "instance", "()", 1});
		cls.methods.push_back({"isWavelabLegacy", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JAlertWindow ---
	{
		ApiClass cls;
		cls.name = "JAlertWindow";
		cls.methods.push_back({"setMessage", "instance", "()", 1});
		cls.methods.push_back({"addButton", "instance", "()", 1});
		cls.methods.push_back({"getNumButtons", "instance", "()", 1});
		cls.methods.push_back({"triggerButtonClick", "instance", "()", 1});
		cls.methods.push_back({"setEscapeKeyCancels", "instance", "()", 1});
		cls.methods.push_back({"addTextEditor", "instance", "()", 1});
		cls.methods.push_back({"getTextEditorContents", "instance", "()", 1});
		cls.methods.push_back({"getTextEditor", "instance", "()", 1});
		cls.methods.push_back({"addComboBox", "instance", "()", 1});
		cls.methods.push_back({"getComboBoxComponent", "instance", "()", 1});
		cls.methods.push_back({"addTextBlock", "instance", "()", 1});
		cls.methods.push_back({"addProgressBarComponent", "instance", "()", 1});
		cls.methods.push_back({"addCustomComponent", "instance", "()", 1});
		cls.methods.push_back({"getNumCustomComponents", "instance", "()", 1});
		cls.methods.push_back({"getCustomComponent", "instance", "()", 1});
		cls.methods.push_back({"removeCustomComponent", "instance", "()", 1});
		cls.methods.push_back({"containsAnyExtraComponents", "instance", "()", 1});
		cls.methods.push_back({"setModalHandler", "instance", "()", 1});
		cls.methods.push_back({"runModalLoop", "instance", "()", 1});
		cls.methods.push_back({"runModalLoopAsync", "instance", "()", 1});
		cls.methods.push_back({"exitModalState", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JAudioFormatManager ---
	{
		ApiClass cls;
		cls.name = "JAudioFormatManager";
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JMemoryBlock ---
	{
		ApiClass cls;
		cls.name = "JMemoryBlock";
		cls.methods.push_back({"insertIntoTable", "instance", "()", 1});
		cls.methods.push_back({"createFromTable", "instance", "()", 1});
		cls.methods.push_back({"getByte", "instance", "()", 1});
		cls.methods.push_back({"setByte", "instance", "()", 1});
		cls.methods.push_back({"getRawAddress", "instance", "()", 1});
		cls.methods.push_back({"getRange", "instance", "()", 1});
		cls.methods.push_back({"toHexString", "instance", "()", 1});
		cls.methods.push_back({"getData", "instance", "()", 1});
		cls.methods.push_back({"getSize", "instance", "()", 1});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"ensureSize", "instance", "()", 1});
		cls.methods.push_back({"fillWith", "instance", "()", 1});
		cls.methods.push_back({"append", "instance", "()", 1});
		cls.methods.push_back({"replaceWith", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "(MemoryBlock, int)", 1});
		cls.methods.push_back({"insert", "instance", "(MemoryBlock, int, int)", 2});
		cls.methods.push_back({"removeSection", "instance", "()", 1});
		cls.methods.push_back({"copyFrom", "instance", "()", 1});
		cls.methods.push_back({"copyTo", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"loadFromHexString", "instance", "()", 1});
		cls.methods.push_back({"toBinaryString", "instance", "()", 1});
		cls.methods.push_back({"toRawString", "instance", "()", 1});
		cls.methods.push_back({"toBinarySafeString", "instance", "()", 1});
		cls.methods.push_back({"toLuaString", "instance", "()", 1});
		cls.methods.push_back({"pushLString", "instance", "()", 1});
		cls.methods.push_back({"toStringWithNulls", "instance", "()", 1});
		cls.methods.push_back({"toStringNoTerminator", "instance", "()", 1});
		cls.methods.push_back({"setBitRange", "instance", "()", 1});
		cls.methods.push_back({"getBitRange", "instance", "()", 1});
		cls.methods.push_back({"toBase64Encoding", "instance", "()", 1});
		cls.methods.push_back({"fromBase64Encoding", "instance", "()", 1});
		cls.methods.push_back({"toLuaTable", "instance", "()", 1});
		cls.methods.push_back({"compressZlib", "instance", "()", 1});
		cls.methods.push_back({"decompressZlib", "instance", "()", 1});
		cls.methods.push_back({"compressGzip", "instance", "()", 1});
		cls.methods.push_back({"decompressGzip", "instance", "()", 1});
		cls.staticMethods.push_back({"fromLuaTable", "static", "()", 1});
		cls.staticMethods.push_back({"fromLuaString", "static", "(String)", 1});
		cls.staticMethods.push_back({"fromLuaString", "static", "(function, String)", 2});
		cls.staticMethods.push_back({"fromLuaStringToAscii", "static", "(String)", 1});
		cls.staticMethods.push_back({"fromLuaStringToAscii", "static", "(function, String)", 2});
		cls.staticMethods.push_back({"fromLuaBinaryString", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JPopupMenu ---
	{
		ApiClass cls;
		cls.name = "JPopupMenu";
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"addItem", "instance", "(int, String, bool, bool, Image)", 1});
		cls.methods.push_back({"addItem", "instance", "(int, String, bool, bool)", 2});
		cls.methods.push_back({"addColouredItem", "instance", "(int, String, Colour, bool, bool, Image)", 1});
		cls.methods.push_back({"addSubMenu", "instance", "()", 1});
		cls.methods.push_back({"addSeparator", "instance", "()", 1});
		cls.methods.push_back({"addColumnBreak", "instance", "()", 1});
		cls.methods.push_back({"addSectionHeader", "instance", "()", 1});
		cls.methods.push_back({"getNumItems", "instance", "()", 1});
		cls.methods.push_back({"setLookAndFeel", "instance", "()", 1});
		cls.methods.push_back({"show", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"show", "instance", "(int)", 2});
		cls.methods.push_back({"showAt", "instance", "(Component*, int)", 1});
		cls.methods.push_back({"showAt", "instance", "(Rectangle<int>, int)", 2});
		cls.methods.push_back({"showAsync", "instance", "()", 1});
		cls.methods.push_back({"showAsync", "instance", "()", 2});
		cls.methods.push_back({"showAtAsync", "instance", "()", 1});
		cls.methods.push_back({"showAtAsync", "instance", "()", 2});
		cls.methods.push_back({"setSliderStyle", "instance", "()", 1});
		cls.methods.push_back({"getSliderStyle", "instance", "()", 1});
		cls.methods.push_back({"setRotaryParameters", "instance", "(float, float, bool)", 1});
		cls.methods.push_back({"setMouseDragSensitivity", "instance", "()", 1});
		cls.methods.push_back({"getMouseDragSensitivity", "instance", "()", 1});
		cls.methods.push_back({"setVelocityBasedMode", "instance", "()", 1});
		cls.methods.push_back({"getVelocityBasedMode", "instance", "()", 1});
		cls.methods.push_back({"setVelocityModeParameters", "instance", "()", 1});
		cls.methods.push_back({"getVelocitySensitivity", "instance", "()", 1});
		cls.methods.push_back({"getVelocityThreshold", "instance", "()", 1});
		cls.methods.push_back({"getVelocityOffset", "instance", "()", 1});
		cls.methods.push_back({"getVelocityModeIsSwappable", "instance", "()", 1});
		cls.methods.push_back({"setSkewFactor", "instance", "()", 1});
		cls.methods.push_back({"setSkewFactorFromMidPoint", "instance", "()", 1});
		cls.methods.push_back({"getSkewFactor", "instance", "()", 1});
		cls.methods.push_back({"setIncDecButtonsMode", "instance", "()", 1});
		cls.methods.push_back({"setTextBoxStyle", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxPosition", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxWidth", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxHeight", "instance", "()", 1});
		cls.methods.push_back({"setTextBoxIsEditable", "instance", "()", 1});
		cls.methods.push_back({"isTextBoxEditable", "instance", "()", 1});
		cls.methods.push_back({"showTextBox", "instance", "()", 1});
		cls.methods.push_back({"hideTextBox", "instance", "()", 1});
		cls.methods.push_back({"setValue", "instance", "(double, NotificationType)", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getValueObject", "instance", "()", 1});
		cls.methods.push_back({"setRange", "instance", "(double, double, double)", 1});
		cls.methods.push_back({"getMaximum", "instance", "()", 1});
		cls.methods.push_back({"getMinimum", "instance", "()", 1});
		cls.methods.push_back({"getInterval", "instance", "()", 1});
		cls.methods.push_back({"getMinValue", "instance", "()", 1});
		cls.methods.push_back({"getMinValueObject", "instance", "()", 1});
		cls.methods.push_back({"setMinValue", "instance", "(double, NotificationType, bool)", 1});
		cls.methods.push_back({"getMaxValue", "instance", "()", 1});
		cls.methods.push_back({"getMaxValueObject", "instance", "()", 1});
		cls.methods.push_back({"setMaxValue", "instance", "(double, NotificationType, bool)", 1});
		cls.methods.push_back({"setMinAndMaxValues", "instance", "(double, double, NotificationType)", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"setDoubleClickReturnValue", "instance", "()", 1});
		cls.methods.push_back({"getDoubleClickReturnValue", "instance", "()", 1});
		cls.methods.push_back({"setChangeNotificationOnlyOnRelease", "instance", "()", 1});
		cls.methods.push_back({"setSliderSnapsToMousePosition", "instance", "()", 1});
		cls.methods.push_back({"getSliderSnapsToMousePosition", "instance", "()", 1});
		cls.methods.push_back({"setPopupDisplayEnabled", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPopupDisplay", "instance", "()", 1});
		cls.methods.push_back({"setPopupMenuEnabled", "instance", "()", 1});
		cls.methods.push_back({"setScrollWheelEnabled", "instance", "()", 1});
		cls.methods.push_back({"getThumbBeingDragged", "instance", "()", 1});
		cls.methods.push_back({"startedDragging", "instance", "()", 1});
		cls.methods.push_back({"stoppedDragging", "instance", "()", 1});
		cls.methods.push_back({"valueChanged", "instance", "()", 1});
		cls.methods.push_back({"getValueFromText", "instance", "()", 1});
		cls.methods.push_back({"getTextFromValue", "instance", "()", 1});
		cls.methods.push_back({"setTextValueSuffix", "instance", "()", 1});
		cls.methods.push_back({"getTextValueSuffix", "instance", "()", 1});
		cls.methods.push_back({"proportionOfLengthToValue", "instance", "()", 1});
		cls.methods.push_back({"valueToProportionOfLength", "instance", "()", 1});
		cls.methods.push_back({"getPositionOfValue", "instance", "()", 1});
		cls.methods.push_back({"updateText", "instance", "()", 1});
		cls.methods.push_back({"isHorizontal", "instance", "()", 1});
		cls.methods.push_back({"isVertical", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JRelativeCoordinate ---
	{
		ApiClass cls;
		cls.name = "JRelativeCoordinate";
		cls.methods.push_back({"resolve", "instance", "()", 1});
		cls.methods.push_back({"references", "instance", "()", 1});
		cls.methods.push_back({"isRecursive", "instance", "()", 1});
		cls.methods.push_back({"isDynamic", "instance", "()", 1});
		cls.methods.push_back({"moveToAbsolute", "instance", "()", 1});
		cls.methods.push_back({"getExpression", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"resolveThreePoints", "instance", "()", 1});
		cls.methods.push_back({"resolveFourCorners", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getPath", "instance", "()", 1});
		cls.methods.push_back({"resetToPerpendicular", "instance", "()", 1});
		cls.staticMethods.push_back({"getInternalCoordForPoint", "static", "()", 1});
		cls.staticMethods.push_back({"getPointForInternalCoord", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- JUCEBigInteger ---
	{
		ApiClass cls;
		cls.name = "JUCEBigInteger";
		cls.methods.push_back({"xor", "instance", "()", 1});
		cls.methods.push_back({"and", "instance", "()", 1});
		cls.methods.push_back({"or", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"isZero", "instance", "()", 1});
		cls.methods.push_back({"isOne", "instance", "()", 1});
		cls.methods.push_back({"toInteger", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clearBit", "instance", "()", 1});
		cls.methods.push_back({"setBit", "instance", "(int)", 1});
		cls.methods.push_back({"setBit", "instance", "()", 2});
		cls.methods.push_back({"setRange", "instance", "()", 1});
		cls.methods.push_back({"insertBit", "instance", "()", 1});
		cls.methods.push_back({"getBitRange", "instance", "()", 1});
		cls.methods.push_back({"getBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"setBitRangeAsInt", "instance", "()", 1});
		cls.methods.push_back({"shiftBits", "instance", "()", 1});
		cls.methods.push_back({"countNumberOfSetBits", "instance", "()", 1});
		cls.methods.push_back({"findNextSetBit", "instance", "()", 1});
		cls.methods.push_back({"findNextClearBit", "instance", "()", 1});
		cls.methods.push_back({"getHighestBit", "instance", "()", 1});
		cls.methods.push_back({"compare", "instance", "()", 1});
		cls.methods.push_back({"compareAbsolute", "instance", "()", 1});
		cls.methods.push_back({"divideBy", "instance", "()", 1});
		cls.methods.push_back({"findGreatestCommonDivisor", "instance", "()", 1});
		cls.methods.push_back({"exponentModulo", "instance", "()", 1});
		cls.methods.push_back({"inverseModulo", "instance", "()", 1});
		cls.methods.push_back({"isNegative", "instance", "()", 1});
		cls.methods.push_back({"setNegative", "instance", "()", 1});
		cls.methods.push_back({"negate", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"parseString", "instance", "()", 1});
		cls.methods.push_back({"toMemoryBlock", "instance", "()", 1});
		cls.methods.push_back({"loadFromMemoryBlock", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Justification ---
	{
		ApiClass cls;
		cls.name = "Justification";
		cls.methods.push_back({"getFlags", "instance", "()", 1});
		cls.methods.push_back({"testFlags", "instance", "()", 1});
		cls.methods.push_back({"getOnlyVerticalFlags", "instance", "()", 1});
		cls.methods.push_back({"getOnlyHorizontalFlags", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- KeyPress ---
	{
		ApiClass cls;
		cls.name = "KeyPress";
		cls.methods.push_back({"isValid", "instance", "()", 1});
		cls.methods.push_back({"getKeyCode", "instance", "()", 1});
		cls.methods.push_back({"getModifiers", "instance", "()", 1});
		cls.methods.push_back({"getTextCharacter", "instance", "()", 1});
		cls.methods.push_back({"isKeyCode", "instance", "()", 1});
		cls.methods.push_back({"getTextDescription", "instance", "()", 1});
		cls.methods.push_back({"getTextDescriptionWithIcons", "instance", "()", 1});
		cls.methods.push_back({"isCurrentlyDown", "instance", "()", 1});
		cls.staticMethods.push_back({"createFromDescription", "static", "()", 1});
		cls.staticMethods.push_back({"isKeyCurrentlyDown", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- LComponent ---
	{
		ApiClass cls;
		cls.name = "LComponent";
		cls.methods.push_back({"setName", "instance", "()", 1});
		cls.methods.push_back({"getComponentID", "instance", "()", 1});
		cls.methods.push_back({"setComponentID", "instance", "()", 1});
		cls.methods.push_back({"setVisible", "instance", "()", 1});
		cls.methods.push_back({"isVisible", "instance", "()", 1});
		cls.methods.push_back({"visibilityChanged", "instance", "()", 1});
		cls.methods.push_back({"isShowing", "instance", "()", 1});
		cls.methods.push_back({"addToDesktop", "instance", "()", 1});
		cls.methods.push_back({"removeFromDesktop", "instance", "()", 1});
		cls.methods.push_back({"isOnDesktop", "instance", "()", 1});
		cls.methods.push_back({"getPeer", "instance", "()", 1});
		cls.methods.push_back({"userTriedToCloseWindow", "instance", "()", 1});
		cls.methods.push_back({"minimisationStateChanged", "instance", "()", 1});
		cls.methods.push_back({"toFront", "instance", "()", 1});
		cls.methods.push_back({"toBack", "instance", "()", 1});
		cls.methods.push_back({"toBehind", "instance", "()", 1});
		cls.methods.push_back({"setAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"isAlwaysOnTop", "instance", "()", 1});
		cls.methods.push_back({"getX", "instance", "()", 1});
		cls.methods.push_back({"getY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getRight", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"getBottom", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalBounds", "instance", "()", 1});
		cls.methods.push_back({"getBoundsInParent", "instance", "()", 1});
		cls.methods.push_back({"getScreenX", "instance", "()", 1});
		cls.methods.push_back({"getScreenY", "instance", "()", 1});
		cls.methods.push_back({"getScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"getScreenBounds", "instance", "()", 1});
		cls.methods.push_back({"getLocalPoint", "instance", "(Component *, Point<int>)", 1});
		cls.methods.push_back({"getLocalArea", "instance", "()", 1});
		cls.methods.push_back({"localPointToGlobal", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"localAreaToGlobal", "instance", "()", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopLeftPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setTopRightPosition", "instance", "(int, int)", 1});
		cls.methods.push_back({"setTopRightPosition", "instance", "(Point<int>)", 2});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"setBounds", "instance", "(Rectangle<int>)", 2});
		cls.methods.push_back({"setBounds", "instance", "(RelativeRectangle)", 3});
		cls.methods.push_back({"setBounds", "instance", "(String)", 4});
		cls.methods.push_back({"setBoundsRelative", "instance", "(Rectangle<float>)", 1});
		cls.methods.push_back({"setBoundsRelative", "instance", "(float, float, float, float)", 2});
		cls.methods.push_back({"setBoundsInset", "instance", "()", 1});
		cls.methods.push_back({"setBoundsToFit", "instance", "()", 1});
		cls.methods.push_back({"setCentrePosition", "instance", "()", 1});
		cls.methods.push_back({"setCentreRelative", "instance", "()", 1});
		cls.methods.push_back({"centreWithSize", "instance", "()", 1});
		cls.methods.push_back({"setTransform", "instance", "()", 1});
		cls.methods.push_back({"getTransform", "instance", "()", 1});
		cls.methods.push_back({"isTransformed", "instance", "()", 1});
		cls.methods.push_back({"proportionOfWidth", "instance", "()", 1});
		cls.methods.push_back({"proportionOfHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentWidth", "instance", "()", 1});
		cls.methods.push_back({"getParentHeight", "instance", "()", 1});
		cls.methods.push_back({"getParentMonitorArea", "instance", "()", 1});
		cls.methods.push_back({"getNumChildComponents", "instance", "()", 1});
		cls.methods.push_back({"getChildComponent", "instance", "()", 1});
		cls.methods.push_back({"getIndexOfChildComponent", "instance", "()", 1});
		cls.methods.push_back({"findChildWithID", "instance", "()", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addChildComponent", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component *, int)", 1});
		cls.methods.push_back({"addAndMakeVisible", "instance", "(Component, int)", 2});
		cls.methods.push_back({"addChildAndSetID", "instance", "()", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(Component *)", 1});
		cls.methods.push_back({"removeChildComponent", "instance", "(int)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildren", "instance", "()", 1});
		cls.methods.push_back({"getParentComponent", "instance", "()", 1});
		cls.methods.push_back({"getTopLevelComponent", "instance", "()", 1});
		cls.methods.push_back({"isParentOf", "instance", "()", 1});
		cls.methods.push_back({"parentHierarchyChanged", "instance", "()", 1});
		cls.methods.push_back({"childrenChanged", "instance", "()", 1});
		cls.methods.push_back({"hitTest", "instance", "()", 1});
		cls.methods.push_back({"setInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"getInterceptsMouseClicks", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(Point<int>)", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 1});
		cls.methods.push_back({"reallyContains", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- LRectangle ---
	{
		ApiClass cls;
		cls.name = "LRectangle";
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"getX", "instance", "()", 1});
		cls.methods.push_back({"getY", "instance", "()", 1});
		cls.methods.push_back({"getWidth", "instance", "()", 1});
		cls.methods.push_back({"getHeight", "instance", "()", 1});
		cls.methods.push_back({"getRight", "instance", "()", 1});
		cls.methods.push_back({"getBottom", "instance", "()", 1});
		cls.methods.push_back({"getCentreX", "instance", "()", 1});
		cls.methods.push_back({"getCentreY", "instance", "()", 1});
		cls.methods.push_back({"getCentre", "instance", "()", 1});
		cls.methods.push_back({"getAspectRatio", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"setPosition", "instance", "(Point<float>)", 1});
		cls.methods.push_back({"setPosition", "instance", "(float, float)", 2});
		cls.methods.push_back({"getTopLeft", "instance", "()", 1});
		cls.methods.push_back({"getTopRight", "instance", "()", 1});
		cls.methods.push_back({"getBottomLeft", "instance", "()", 1});
		cls.methods.push_back({"getBottomRight", "instance", "()", 1});
		cls.methods.push_back({"setSize", "instance", "()", 1});
		cls.methods.push_back({"setBounds", "instance", "()", 1});
		cls.methods.push_back({"setX", "instance", "()", 1});
		cls.methods.push_back({"setY", "instance", "()", 1});
		cls.methods.push_back({"setWidth", "instance", "()", 1});
		cls.methods.push_back({"setHeight", "instance", "()", 1});
		cls.methods.push_back({"withX", "instance", "()", 1});
		cls.methods.push_back({"withY", "instance", "()", 1});
		cls.methods.push_back({"withPosition", "instance", "(Point<float>)", 1});
		cls.methods.push_back({"withPosition", "instance", "(float, float)", 2});
		cls.methods.push_back({"withZeroOrigin", "instance", "()", 1});
		cls.methods.push_back({"withWidth", "instance", "()", 1});
		cls.methods.push_back({"withHeight", "instance", "()", 1});
		cls.methods.push_back({"withSize", "instance", "()", 1});
		cls.methods.push_back({"setLeft", "instance", "()", 1});
		cls.methods.push_back({"withLeft", "instance", "()", 1});
		cls.methods.push_back({"setTop", "instance", "()", 1});
		cls.methods.push_back({"withTop", "instance", "()", 1});
		cls.methods.push_back({"setRight", "instance", "()", 1});
		cls.methods.push_back({"withRight", "instance", "()", 1});
		cls.methods.push_back({"setBottom", "instance", "()", 1});
		cls.methods.push_back({"withBottom", "instance", "()", 1});
		cls.methods.push_back({"translate", "instance", "()", 1});
		cls.methods.push_back({"translated", "instance", "()", 1});
		cls.methods.push_back({"expand", "instance", "()", 1});
		cls.methods.push_back({"expanded", "instance", "(float, float)", 1});
		cls.methods.push_back({"expanded", "instance", "(float)", 2});
		cls.methods.push_back({"reduce", "instance", "()", 1});
		cls.methods.push_back({"reduced", "instance", "(float, float)", 1});
		cls.methods.push_back({"reduced", "instance", "(float)", 2});
		cls.methods.push_back({"removeFromTop", "instance", "()", 1});
		cls.methods.push_back({"removeFromLeft", "instance", "()", 1});
		cls.methods.push_back({"removeFromRight", "instance", "()", 1});
		cls.methods.push_back({"removeFromBottom", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(float, float)", 1});
		cls.methods.push_back({"contains", "instance", "(Point<float>)", 2});
		cls.methods.push_back({"contains", "instance", "(Rectangle<float>)", 3});
		cls.methods.push_back({"getConstrainedPoint", "instance", "()", 1});
		cls.methods.push_back({"getIntersection", "instance", "()", 1});
		cls.methods.push_back({"getUnion", "instance", "()", 1});
		cls.methods.push_back({"enlargeIfAdjacent", "instance", "()", 1});
		cls.methods.push_back({"reduceIfPartlyContainedIn", "instance", "()", 1});
		cls.methods.push_back({"transformedBy", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"leftTopRightBottom", "instance", "()", 1});
		cls.methods.push_back({"findAreaContainingPoints", "instance", "()", 1});
		cls.methods.push_back({"intersectRectangles", "instance", "()", 1});
		cls.methods.push_back({"fromString", "instance", "()", 1});
		cls.methods.push_back({"toInt", "instance", "()", 1});
		cls.methods.push_back({"resolve", "instance", "()", 1});
		cls.methods.push_back({"moveToAbsolute", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 2});
		cls.methods.push_back({"isDynamic", "instance", "()", 1});
		cls.methods.push_back({"resolve", "instance", "()", 2});
		cls.methods.push_back({"references", "instance", "()", 1});
		cls.methods.push_back({"isRecursive", "instance", "()", 1});
		cls.methods.push_back({"isDynamic", "instance", "()", 2});
		cls.methods.push_back({"moveToAbsolute", "instance", "()", 2});
		cls.methods.push_back({"getExpression", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 3});
		cls.methods.push_back({"resolveThreePoints", "instance", "()", 1});
		cls.methods.push_back({"resolveFourCorners", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getPath", "instance", "()", 1});
		cls.methods.push_back({"resetToPerpendicular", "instance", "()", 1});
		cls.staticMethods.push_back({"getInternalCoordForPoint", "static", "()", 1});
		cls.staticMethods.push_back({"getPointForInternalCoord", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- LStringArray ---
	{
		ApiClass cls;
		cls.name = "LStringArray";
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "()", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 1});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "()", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "(bool)", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- LookAndFeel ---
	{
		ApiClass cls;
		cls.name = "LookAndFeel";
		cls.methods.push_back({"setMethod", "instance", "()", 1});
		cls.methods.push_back({"setImplementation", "instance", "()", 1});
		cls.staticMethods.push_back({"createLabel", "static", "()", 1});
		cls.staticMethods.push_back({"createTextButton", "static", "()", 1});
		cls.staticMethods.push_back({"createImageButton", "static", "()", 1});
		cls.staticMethods.push_back({"createToggleButton", "static", "()", 1});
		cls.staticMethods.push_back({"createDropShadowEffect", "static", "()", 1});
		cls.staticMethods.push_back({"createGlowEffect", "static", "()", 1});
		cls.staticMethods.push_back({"createDrawableComposite", "static", "()", 1});
		cls.staticMethods.push_back({"createDrawableImage", "static", "()", 1});
		cls.staticMethods.push_back({"createDrawablePath", "static", "()", 1});
		cls.staticMethods.push_back({"createDrawableRectangle", "static", "()", 1});
		cls.staticMethods.push_back({"createDrawableText", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Ltime ---
	{
		ApiClass cls;
		cls.name = "Ltime";
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "(bool)", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "(bool)", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- MidiBuffer ---
	{
		ApiClass cls;
		cls.name = "MidiBuffer";
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "(int, int)", 2});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"getNumEvents", "instance", "()", 1});
		cls.methods.push_back({"addEvent", "instance", "(MidiMessage, int)", 1});
		cls.methods.push_back({"addEvents", "instance", "(MidiBuffer, int, int, int)", 1});
		cls.methods.push_back({"getFirstEventTime", "instance", "()", 1});
		cls.methods.push_back({"getLastEventTime", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"ensureSize", "instance", "()", 1});
		cls.methods.push_back({"setNextSamplePosition", "instance", "()", 1});
		cls.methods.push_back({"getNextEvent", "instance", "(MidiMessage, int)", 1});
		classMap[cls.name] = cls;
	}

	// --- MidiKeyboardComponent ---
	{
		ApiClass cls;
		cls.name = "MidiKeyboardComponent";
		cls.methods.push_back({"getRawData", "instance", "()", 1});
		cls.methods.push_back({"getRawDataSize", "instance", "()", 1});
		cls.methods.push_back({"getTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"setTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"addToTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"getChannel", "instance", "()", 1});
		cls.methods.push_back({"isForChannel", "instance", "()", 1});
		cls.methods.push_back({"setChannel", "instance", "()", 1});
		cls.methods.push_back({"isSysEx", "instance", "()", 1});
		cls.methods.push_back({"getSysExData", "instance", "()", 1});
		cls.methods.push_back({"getSysExDataSize", "instance", "()", 1});
		cls.methods.push_back({"isNoteOn", "instance", "()", 1});
		cls.methods.push_back({"isNoteOff", "instance", "()", 1});
		cls.methods.push_back({"isNoteOnOrOff", "instance", "()", 1});
		cls.methods.push_back({"getNoteNumber", "instance", "()", 1});
		cls.methods.push_back({"setNoteNumber", "instance", "()", 1});
		cls.methods.push_back({"getVelocity", "instance", "()", 1});
		cls.methods.push_back({"getFloatVelocity", "instance", "()", 1});
		cls.methods.push_back({"setVelocity", "instance", "()", 1});
		cls.methods.push_back({"multiplyVelocity", "instance", "()", 1});
		cls.methods.push_back({"isSustainPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSustainPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isSostenutoPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSostenutoPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isSoftPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSoftPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isProgramChange", "instance", "()", 1});
		cls.methods.push_back({"getProgramChangeNumber", "instance", "()", 1});
		cls.methods.push_back({"isPitchWheel", "instance", "()", 1});
		cls.methods.push_back({"getPitchWheelValue", "instance", "()", 1});
		cls.methods.push_back({"isAftertouch", "instance", "()", 1});
		cls.methods.push_back({"getAfterTouchValue", "instance", "()", 1});
		cls.methods.push_back({"isChannelPressure", "instance", "()", 1});
		cls.methods.push_back({"getChannelPressureValue", "instance", "()", 1});
		cls.methods.push_back({"isController", "instance", "()", 1});
		cls.methods.push_back({"getControllerNumber", "instance", "()", 1});
		cls.methods.push_back({"getControllerValue", "instance", "()", 1});
		cls.methods.push_back({"isControllerOfType", "instance", "()", 1});
		cls.methods.push_back({"isAllNotesOff", "instance", "()", 1});
		cls.methods.push_back({"isAllSoundOff", "instance", "()", 1});
		cls.methods.push_back({"isMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventType", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventData", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventLength", "instance", "()", 1});
		cls.methods.push_back({"isTrackMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isEndOfTrackMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isTrackNameEvent", "instance", "()", 1});
		cls.methods.push_back({"isTextMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTextFromTextMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isTempoMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTempoMetaEventTickLength", "instance", "()", 1});
		cls.methods.push_back({"getTempoSecondsPerQuarterNote", "instance", "()", 1});
		cls.methods.push_back({"isTimeSignatureMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTimeSignatureInfo", "instance", "()", 1});
		cls.methods.push_back({"isKeySignatureMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getKeySignatureNumberOfSharpsOrFlats", "instance", "()", 1});
		cls.methods.push_back({"isMidiChannelMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getMidiChannelMetaEventChannel", "instance", "()", 1});
		cls.methods.push_back({"isActiveSense", "instance", "()", 1});
		cls.methods.push_back({"isMidiStart", "instance", "()", 1});
		cls.methods.push_back({"isMidiContinue", "instance", "()", 1});
		cls.methods.push_back({"isMidiStop", "instance", "()", 1});
		cls.methods.push_back({"isMidiClock", "instance", "()", 1});
		cls.methods.push_back({"isSongPositionPointer", "instance", "()", 1});
		cls.methods.push_back({"getSongPositionPointerMidiBeat", "instance", "()", 1});
		cls.methods.push_back({"isQuarterFrame", "instance", "()", 1});
		cls.methods.push_back({"getQuarterFrameSequenceNumber", "instance", "()", 1});
		cls.methods.push_back({"getQuarterFrameValue", "instance", "()", 1});
		cls.methods.push_back({"isFullFrame", "instance", "()", 1});
		cls.methods.push_back({"isMidiMachineControlMessage", "instance", "()", 1});
		cls.methods.push_back({"getMidiMachineControlCommand", "instance", "()", 1});
		cls.methods.push_back({"isMidiMachineControlGoto", "instance", "()", 1});
		cls.staticMethods.push_back({"noteOn", "static", "()", 1});
		cls.staticMethods.push_back({"noteOn", "static", "(int, int, uint8)", 2});
		cls.staticMethods.push_back({"noteOff", "static", "(int, int, float)", 1});
		cls.staticMethods.push_back({"noteOff", "static", "(int, int, uint8)", 2});
		cls.staticMethods.push_back({"programChange", "static", "()", 1});
		cls.staticMethods.push_back({"pitchWheel", "static", "()", 1});
		cls.staticMethods.push_back({"aftertouchChange", "static", "()", 1});
		cls.staticMethods.push_back({"channelPressureChange", "static", "()", 1});
		cls.staticMethods.push_back({"controllerEvent", "static", "()", 1});
		cls.staticMethods.push_back({"allNotesOff", "static", "()", 1});
		cls.staticMethods.push_back({"allSoundOff", "static", "()", 1});
		cls.staticMethods.push_back({"allControllersOff", "static", "()", 1});
		cls.staticMethods.push_back({"endOfTrack", "static", "()", 1});
		cls.staticMethods.push_back({"tempoMetaEvent", "static", "()", 1});
		cls.staticMethods.push_back({"timeSignatureMetaEvent", "static", "()", 1});
		cls.staticMethods.push_back({"midiChannelMetaEvent", "static", "()", 1});
		cls.staticMethods.push_back({"midiStart", "static", "()", 1});
		cls.staticMethods.push_back({"midiContinue", "static", "()", 1});
		cls.staticMethods.push_back({"midiStop", "static", "()", 1});
		cls.staticMethods.push_back({"midiClock", "static", "()", 1});
		cls.staticMethods.push_back({"songPositionPointer", "static", "()", 1});
		cls.staticMethods.push_back({"quarterFrame", "static", "()", 1});
		cls.staticMethods.push_back({"fullFrame", "static", "()", 1});
		cls.staticMethods.push_back({"midiMachineControlCommand", "static", "()", 1});
		cls.staticMethods.push_back({"midiMachineControlGoto", "static", "()", 1});
		cls.staticMethods.push_back({"masterVolume", "static", "()", 1});
		cls.staticMethods.push_back({"createSysExMessage", "static", "()", 1});
		cls.staticMethods.push_back({"readVariableLengthVal", "static", "()", 1});
		cls.staticMethods.push_back({"getMessageLengthFromFirstByte", "static", "()", 1});
		cls.staticMethods.push_back({"getMidiNoteName", "static", "()", 1});
		cls.staticMethods.push_back({"getMidiNoteInHertz", "static", "()", 1});
		cls.staticMethods.push_back({"getGMInstrumentName", "static", "()", 1});
		cls.staticMethods.push_back({"getGMInstrumentBankName", "static", "()", 1});
		cls.staticMethods.push_back({"getRhythmInstrumentName", "static", "()", 1});
		cls.staticMethods.push_back({"getControllerName", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- MidiMessage ---
	{
		ApiClass cls;
		cls.name = "MidiMessage";
		cls.methods.push_back({"getRawData", "instance", "()", 1});
		cls.methods.push_back({"getRawDataSize", "instance", "()", 1});
		cls.methods.push_back({"getTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"setTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"addToTimeStamp", "instance", "()", 1});
		cls.methods.push_back({"getChannel", "instance", "()", 1});
		cls.methods.push_back({"isForChannel", "instance", "()", 1});
		cls.methods.push_back({"setChannel", "instance", "()", 1});
		cls.methods.push_back({"isSysEx", "instance", "()", 1});
		cls.methods.push_back({"getSysExData", "instance", "()", 1});
		cls.methods.push_back({"getSysExDataSize", "instance", "()", 1});
		cls.methods.push_back({"isNoteOn", "instance", "()", 1});
		cls.methods.push_back({"isNoteOff", "instance", "()", 1});
		cls.methods.push_back({"isNoteOnOrOff", "instance", "()", 1});
		cls.methods.push_back({"getNoteNumber", "instance", "()", 1});
		cls.methods.push_back({"setNoteNumber", "instance", "()", 1});
		cls.methods.push_back({"getVelocity", "instance", "()", 1});
		cls.methods.push_back({"getFloatVelocity", "instance", "()", 1});
		cls.methods.push_back({"setVelocity", "instance", "()", 1});
		cls.methods.push_back({"multiplyVelocity", "instance", "()", 1});
		cls.methods.push_back({"isSustainPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSustainPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isSostenutoPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSostenutoPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isSoftPedalOn", "instance", "()", 1});
		cls.methods.push_back({"isSoftPedalOff", "instance", "()", 1});
		cls.methods.push_back({"isProgramChange", "instance", "()", 1});
		cls.methods.push_back({"getProgramChangeNumber", "instance", "()", 1});
		cls.methods.push_back({"isPitchWheel", "instance", "()", 1});
		cls.methods.push_back({"getPitchWheelValue", "instance", "()", 1});
		cls.methods.push_back({"isAftertouch", "instance", "()", 1});
		cls.methods.push_back({"getAfterTouchValue", "instance", "()", 1});
		cls.methods.push_back({"isChannelPressure", "instance", "()", 1});
		cls.methods.push_back({"getChannelPressureValue", "instance", "()", 1});
		cls.methods.push_back({"isController", "instance", "()", 1});
		cls.methods.push_back({"getControllerNumber", "instance", "()", 1});
		cls.methods.push_back({"getControllerValue", "instance", "()", 1});
		cls.methods.push_back({"isControllerOfType", "instance", "()", 1});
		cls.methods.push_back({"isAllNotesOff", "instance", "()", 1});
		cls.methods.push_back({"isAllSoundOff", "instance", "()", 1});
		cls.methods.push_back({"isMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventType", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventData", "instance", "()", 1});
		cls.methods.push_back({"getMetaEventLength", "instance", "()", 1});
		cls.methods.push_back({"isTrackMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isEndOfTrackMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isTrackNameEvent", "instance", "()", 1});
		cls.methods.push_back({"isTextMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTextFromTextMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"isTempoMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTempoMetaEventTickLength", "instance", "()", 1});
		cls.methods.push_back({"getTempoSecondsPerQuarterNote", "instance", "()", 1});
		cls.methods.push_back({"isTimeSignatureMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getTimeSignatureInfo", "instance", "()", 1});
		cls.methods.push_back({"isKeySignatureMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getKeySignatureNumberOfSharpsOrFlats", "instance", "()", 1});
		cls.methods.push_back({"isMidiChannelMetaEvent", "instance", "()", 1});
		cls.methods.push_back({"getMidiChannelMetaEventChannel", "instance", "()", 1});
		cls.methods.push_back({"isActiveSense", "instance", "()", 1});
		cls.methods.push_back({"isMidiStart", "instance", "()", 1});
		cls.methods.push_back({"isMidiContinue", "instance", "()", 1});
		cls.methods.push_back({"isMidiStop", "instance", "()", 1});
		cls.methods.push_back({"isMidiClock", "instance", "()", 1});
		cls.methods.push_back({"isSongPositionPointer", "instance", "()", 1});
		cls.methods.push_back({"getSongPositionPointerMidiBeat", "instance", "()", 1});
		cls.methods.push_back({"isQuarterFrame", "instance", "()", 1});
		cls.methods.push_back({"getQuarterFrameSequenceNumber", "instance", "()", 1});
		cls.methods.push_back({"getQuarterFrameValue", "instance", "()", 1});
		cls.methods.push_back({"isFullFrame", "instance", "()", 1});
		cls.methods.push_back({"isMidiMachineControlMessage", "instance", "()", 1});
		cls.methods.push_back({"getMidiMachineControlCommand", "instance", "()", 1});
		cls.methods.push_back({"isMidiMachineControlGoto", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ModifierKeys ---
	{
		ApiClass cls;
		cls.name = "ModifierKeys";
		cls.methods.push_back({"isCommandDown", "instance", "()", 1});
		cls.methods.push_back({"isPopupMenu", "instance", "()", 1});
		cls.methods.push_back({"isLeftButtonDown", "instance", "()", 1});
		cls.methods.push_back({"isRightButtonDown", "instance", "()", 1});
		cls.methods.push_back({"isMiddleButtonDown", "instance", "()", 1});
		cls.methods.push_back({"isAnyModifierKeyDown", "instance", "()", 1});
		cls.methods.push_back({"isShiftDown", "instance", "()", 1});
		cls.methods.push_back({"isCtrlDown", "instance", "()", 1});
		cls.methods.push_back({"isAltDown", "instance", "()", 1});
		cls.methods.push_back({"getRawFlags", "instance", "()", 1});
		cls.methods.push_back({"testFlags", "instance", "()", 1});
		cls.methods.push_back({"getNumMouseButtonsDown", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentModifiers", "static", "()", 1});
		cls.staticMethods.push_back({"getCurrentModifiersRealtime", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- MouseEvent ---
	{
		ApiClass cls;
		cls.name = "MouseEvent";
		cls.methods.push_back({"getMouseDownX", "instance", "()", 1});
		cls.methods.push_back({"getMouseDownY", "instance", "()", 1});
		cls.methods.push_back({"getDistanceFromDragStart", "instance", "()", 1});
		cls.methods.push_back({"getDistanceFromDragStartX", "instance", "()", 1});
		cls.methods.push_back({"getDistanceFromDragStartY", "instance", "()", 1});
		cls.methods.push_back({"mouseWasClicked", "instance", "()", 1});
		cls.methods.push_back({"getNumberOfClicks", "instance", "()", 1});
		cls.methods.push_back({"getLengthOfMousePress", "instance", "()", 1});
		cls.methods.push_back({"getScreenX", "instance", "()", 1});
		cls.methods.push_back({"getScreenY", "instance", "()", 1});
		cls.methods.push_back({"getMouseDownScreenX", "instance", "()", 1});
		cls.methods.push_back({"getMouseDownScreenY", "instance", "()", 1});
		cls.methods.push_back({"getMouseDownPosition", "instance", "()", 1});
		cls.methods.push_back({"getOffsetFromDragStart", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"getScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"getMouseDownScreenPosition", "instance", "()", 1});
		cls.methods.push_back({"setScreenPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- NotificationType ---
	{
		ApiClass cls;
		cls.name = "NotificationType";
		cls.methods.push_back({"setSliderStyle", "instance", "()", 1});
		cls.methods.push_back({"getSliderStyle", "instance", "()", 1});
		cls.methods.push_back({"setRotaryParameters", "instance", "(float, float, bool)", 1});
		cls.methods.push_back({"setMouseDragSensitivity", "instance", "()", 1});
		cls.methods.push_back({"getMouseDragSensitivity", "instance", "()", 1});
		cls.methods.push_back({"setVelocityBasedMode", "instance", "()", 1});
		cls.methods.push_back({"getVelocityBasedMode", "instance", "()", 1});
		cls.methods.push_back({"setVelocityModeParameters", "instance", "()", 1});
		cls.methods.push_back({"getVelocitySensitivity", "instance", "()", 1});
		cls.methods.push_back({"getVelocityThreshold", "instance", "()", 1});
		cls.methods.push_back({"getVelocityOffset", "instance", "()", 1});
		cls.methods.push_back({"getVelocityModeIsSwappable", "instance", "()", 1});
		cls.methods.push_back({"setSkewFactor", "instance", "()", 1});
		cls.methods.push_back({"setSkewFactorFromMidPoint", "instance", "()", 1});
		cls.methods.push_back({"getSkewFactor", "instance", "()", 1});
		cls.methods.push_back({"setIncDecButtonsMode", "instance", "()", 1});
		cls.methods.push_back({"setTextBoxStyle", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxPosition", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxWidth", "instance", "()", 1});
		cls.methods.push_back({"getTextBoxHeight", "instance", "()", 1});
		cls.methods.push_back({"setTextBoxIsEditable", "instance", "()", 1});
		cls.methods.push_back({"isTextBoxEditable", "instance", "()", 1});
		cls.methods.push_back({"showTextBox", "instance", "()", 1});
		cls.methods.push_back({"hideTextBox", "instance", "()", 1});
		cls.methods.push_back({"setValue", "instance", "()", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getValueObject", "instance", "()", 1});
		cls.methods.push_back({"setRange", "instance", "(double, double, double)", 1});
		cls.methods.push_back({"getMaximum", "instance", "()", 1});
		cls.methods.push_back({"getMinimum", "instance", "()", 1});
		cls.methods.push_back({"getInterval", "instance", "()", 1});
		cls.methods.push_back({"getMinValue", "instance", "()", 1});
		cls.methods.push_back({"getMinValueObject", "instance", "()", 1});
		cls.methods.push_back({"setMinValue", "instance", "(double, NotificationType, bool)", 1});
		cls.methods.push_back({"getMaxValue", "instance", "()", 1});
		cls.methods.push_back({"getMaxValueObject", "instance", "()", 1});
		cls.methods.push_back({"setMaxValue", "instance", "(double, NotificationType, bool)", 1});
		cls.methods.push_back({"setMinAndMaxValues", "instance", "(double, double, NotificationType)", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"setDoubleClickReturnValue", "instance", "()", 1});
		cls.methods.push_back({"getDoubleClickReturnValue", "instance", "()", 1});
		cls.methods.push_back({"setChangeNotificationOnlyOnRelease", "instance", "()", 1});
		cls.methods.push_back({"setSliderSnapsToMousePosition", "instance", "()", 1});
		cls.methods.push_back({"getSliderSnapsToMousePosition", "instance", "()", 1});
		cls.methods.push_back({"setPopupDisplayEnabled", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPopupDisplay", "instance", "()", 1});
		cls.methods.push_back({"setPopupMenuEnabled", "instance", "()", 1});
		cls.methods.push_back({"setScrollWheelEnabled", "instance", "()", 1});
		cls.methods.push_back({"getThumbBeingDragged", "instance", "()", 1});
		cls.methods.push_back({"startedDragging", "instance", "()", 1});
		cls.methods.push_back({"stoppedDragging", "instance", "()", 1});
		cls.methods.push_back({"valueChanged", "instance", "()", 1});
		cls.methods.push_back({"getValueFromText", "instance", "()", 1});
		cls.methods.push_back({"getTextFromValue", "instance", "()", 1});
		cls.methods.push_back({"setTextValueSuffix", "instance", "()", 1});
		cls.methods.push_back({"getTextValueSuffix", "instance", "()", 1});
		cls.methods.push_back({"proportionOfLengthToValue", "instance", "()", 1});
		cls.methods.push_back({"valueToProportionOfLength", "instance", "()", 1});
		cls.methods.push_back({"getPositionOfValue", "instance", "()", 1});
		cls.methods.push_back({"updateText", "instance", "()", 1});
		cls.methods.push_back({"isHorizontal", "instance", "()", 1});
		cls.methods.push_back({"isVertical", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- OggVorbisAudioFormat ---
	{
		ApiClass cls;
		cls.name = "OggVorbisAudioFormat";
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"createWriterFor", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"estimateOggFileQuality", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 2});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"canHandleFile", "instance", "()", 2});
		cls.methods.push_back({"createReaderFor", "instance", "()", 2});
		cls.methods.push_back({"createWriterFor", "instance", "()", 2});
		cls.methods.push_back({"isCompressed", "instance", "()", 2});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 2});
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 3});
		cls.methods.push_back({"canDoStereo", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 3});
		cls.methods.push_back({"isCompressed", "instance", "()", 3});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 4});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 3});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Path ---
	{
		ApiClass cls;
		cls.name = "Path";
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getBoundsTransformed", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "(float, float, float)", 1});
		cls.methods.push_back({"contains", "instance", "(Point<float>, float)", 2});
		cls.methods.push_back({"intersectsLine", "instance", "()", 1});
		cls.methods.push_back({"getClippedLine", "instance", "()", 1});
		cls.methods.push_back({"getLength", "instance", "()", 1});
		cls.methods.push_back({"getPointAlongPath", "instance", "()", 1});
		cls.methods.push_back({"getNearestPoint", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"startNewSubPath", "instance", "(float, float)", 1});
		cls.methods.push_back({"startNewSubPath", "instance", "(Point<float>)", 2});
		cls.methods.push_back({"closeSubPath", "instance", "()", 1});
		cls.methods.push_back({"lineTo", "instance", "(float, float)", 1});
		cls.methods.push_back({"lineTo", "instance", "(Point<float>)", 2});
		cls.methods.push_back({"quadraticTo", "instance", "(float, float, float, float)", 1});
		cls.methods.push_back({"quadraticTo", "instance", "(Point<float>, Point<float>)", 2});
		cls.methods.push_back({"cubicTo", "instance", "(float, float, float, float, float, float)", 1});
		cls.methods.push_back({"cubicTo", "instance", "(Point<float>, Point<float>, Point<float>)", 2});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		cls.methods.push_back({"addRectangle", "instance", "(float, float, float, float)", 1});
		cls.methods.push_back({"addRectangle", "instance", "(Rectangle<float>)", 2});
		cls.methods.push_back({"addRoundedRectangle", "instance", "(float, float, float, float, float)", 1});
		cls.methods.push_back({"addRoundedRectangle", "instance", "(float, float, float, float, float, float)", 2});
		cls.methods.push_back({"addRoundedRectangle", "instance",
							   "(float, float, float, float, float, float, bool, bool, bool, bool)", 3});
		cls.methods.push_back({"addRoundedRectangle", "instance", "(Rectangle<float>, float, float)", 4});
		cls.methods.push_back({"addTriangle", "instance", "(float, float, float, float, float, float)", 1});
		cls.methods.push_back({"addQuadrilateral", "instance", "()", 1});
		cls.methods.push_back({"addEllipse", "instance", "(float, float, float, float)", 1});
		cls.methods.push_back({"addEllipse", "instance", "(Rectangle<float>)", 2});
		cls.methods.push_back({"addArc", "instance", "()", 1});
		cls.methods.push_back({"addCentredArc", "instance", "()", 1});
		cls.methods.push_back({"addPieSegment", "instance", "(float, float, float, float, float, float, float)", 1});
		cls.methods.push_back({"addPieSegment", "instance", "(Rectangle<float>, float, float, float)", 2});
		cls.methods.push_back({"addLineSegment", "instance", "()", 1});
		cls.methods.push_back({"addArrow", "instance", "()", 1});
		cls.methods.push_back({"addPolygon", "instance", "()", 1});
		cls.methods.push_back({"addStar", "instance", "()", 1});
		cls.methods.push_back({"addBubble", "instance", "()", 1});
		cls.methods.push_back({"addPath", "instance", "()", 1});
		cls.methods.push_back({"addPath", "instance", "()", 2});
		cls.methods.push_back({"swapWithPath", "instance", "()", 1});
		cls.methods.push_back({"applyTransform", "instance", "()", 1});
		cls.methods.push_back({"scaleToFit", "instance", "()", 1});
		cls.methods.push_back(
			{"getTransformToScaleToFit", "instance", "(float, float, float, float, bool, Justification)", 1});
		cls.methods.push_back({"getTransformToScaleToFit", "instance", "(Rectangle<float>, bool, //)", 2});
		cls.methods.push_back({"createPathWithRoundedCorners", "instance", "()", 1});
		cls.methods.push_back({"setUsingNonZeroWinding", "instance", "()", 1});
		cls.methods.push_back({"isUsingNonZeroWinding", "instance", "()", 1});
		cls.methods.push_back({"loadPathFromStream", "instance", "()", 1});
		cls.methods.push_back({"loadPathFromData", "instance", "()", 1});
		cls.methods.push_back({"writePathToStream", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"restoreFromString", "instance", "()", 1});
		cls.methods.push_back({"createStrokedPath", "instance", "()", 1});
		cls.methods.push_back({"createDashedStroke", "instance", "()", 1});
		cls.methods.push_back({"createStrokeWithArrowheads", "instance", "()", 1});
		cls.methods.push_back({"getStrokeThickness", "instance", "()", 1});
		cls.methods.push_back({"setStrokeThickness", "instance", "()", 1});
		cls.methods.push_back({"getJointStyle", "instance", "()", 1});
		cls.methods.push_back({"setJointStyle", "instance", "()", 1});
		cls.methods.push_back({"getEndStyle", "instance", "()", 1});
		cls.methods.push_back({"setEndStyle", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- PathStrokeType ---
	{
		ApiClass cls;
		cls.name = "PathStrokeType";
		cls.methods.push_back({"createStrokedPath", "instance", "()", 1});
		cls.methods.push_back({"createDashedStroke", "instance", "()", 1});
		cls.methods.push_back({"createStrokeWithArrowheads", "instance", "()", 1});
		cls.methods.push_back({"getStrokeThickness", "instance", "()", 1});
		cls.methods.push_back({"setStrokeThickness", "instance", "()", 1});
		cls.methods.push_back({"getJointStyle", "instance", "()", 1});
		cls.methods.push_back({"setJointStyle", "instance", "()", 1});
		cls.methods.push_back({"getEndStyle", "instance", "()", 1});
		cls.methods.push_back({"setEndStyle", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- PluginHostType ---
	{
		ApiClass cls;
		cls.name = "PluginHostType";
		cls.methods.push_back({"getHostDescription", "instance", "()", 1});
		cls.methods.push_back({"getHostPath", "instance", "()", 1});
		cls.methods.push_back({"getPluginLoadedAs", "instance", "()", 1});
		cls.methods.push_back({"isAbletonLive", "instance", "()", 1});
		cls.methods.push_back({"isArdour", "instance", "()", 1});
		cls.methods.push_back({"isBitwigStudio", "instance", "()", 1});
		cls.methods.push_back({"isCubase", "instance", "()", 1});
		cls.methods.push_back({"isCubaseBridged", "instance", "()", 1});
		cls.methods.push_back({"isDigitalPerformer", "instance", "()", 1});
		cls.methods.push_back({"isFruityLoops", "instance", "()", 1});
		cls.methods.push_back({"isGarageBand", "instance", "()", 1});
		cls.methods.push_back({"isLogic", "instance", "()", 1});
		cls.methods.push_back({"isMainStage", "instance", "()", 1});
		cls.methods.push_back({"isNuendo", "instance", "()", 1});
		cls.methods.push_back({"isPremiere", "instance", "()", 1});
		cls.methods.push_back({"isProTools", "instance", "()", 1});
		cls.methods.push_back({"isReason", "instance", "()", 1});
		cls.methods.push_back({"isReaper", "instance", "()", 1});
		cls.methods.push_back({"isReceptor", "instance", "()", 1});
		cls.methods.push_back({"isRenoise", "instance", "()", 1});
		cls.methods.push_back({"isSamplitude", "instance", "()", 1});
		cls.methods.push_back({"isSonar", "instance", "()", 1});
		cls.methods.push_back({"isTracktion", "instance", "()", 1});
		cls.methods.push_back({"isWaveBurner", "instance", "()", 1});
		cls.methods.push_back({"isWavelabLegacy", "instance", "()", 1});
		cls.staticMethods.push_back({"getOperatingSystemName", "static", "()", 1});
		cls.staticMethods.push_back({"getOperatingSystemType", "static", "()", 1});
		cls.staticMethods.push_back({"getDeviceDescription", "static", "()", 1});
		cls.staticMethods.push_back({"getDeviceManufacturer", "static", "()", 1});
		cls.staticMethods.push_back({"isOperatingSystem64Bit", "static", "()", 1});
		cls.staticMethods.push_back({"getMemorySizeInMegabytes", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuVendor", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuModel", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuSpeedInMegahertz", "static", "()", 1});
		cls.staticMethods.push_back({"getLogonName", "static", "()", 1});
		cls.staticMethods.push_back({"getFullUserName", "static", "()", 1});
		cls.staticMethods.push_back({"getComputerName", "static", "()", 1});
		cls.staticMethods.push_back({"getUserLanguage", "static", "()", 1});
		cls.staticMethods.push_back({"getUserRegion", "static", "()", 1});
		cls.staticMethods.push_back({"getDisplayLanguage", "static", "()", 1});
		cls.staticMethods.push_back({"getPageSize", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- RSATools ---
	{
		ApiClass cls;
		cls.name = "RSATools";
		cls.staticMethods.push_back({"createKeyPair", "static", "(int)", 1});
		cls.staticMethods.push_back({"getDummy", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Random ---
	{
		ApiClass cls;
		cls.name = "Random";
		cls.methods.push_back({"nextInt", "instance", "()", 1});
		cls.methods.push_back({"nextInt", "instance", "(int)", 2});
		cls.methods.push_back({"nextInt64", "instance", "()", 1});
		cls.methods.push_back({"nextFloat", "instance", "()", 1});
		cls.methods.push_back({"nextDouble", "instance", "()", 1});
		cls.methods.push_back({"nextBool", "instance", "()", 1});
		cls.methods.push_back({"nextLargeNumber", "instance", "()", 1});
		cls.methods.push_back({"fillBitsRandomly", "instance", "(void *, size_t)", 1});
		cls.methods.push_back({"fillBitsRandomly", "instance", "(BigInteger, int, int)", 2});
		cls.methods.push_back({"setSeed", "instance", "()", 1});
		cls.methods.push_back({"combineSeed", "instance", "()", 1});
		cls.methods.push_back({"setSeedRandomly", "instance", "()", 1});
		cls.staticMethods.push_back({"getSystemRandom", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- RectanglePlacement ---
	{
		ApiClass cls;
		cls.name = "RectanglePlacement";
		cls.methods.push_back({"getFlags", "instance", "()", 1});
		cls.methods.push_back({"testFlags", "instance", "()", 1});
		cls.methods.push_back({"applyTo", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- RelativeParallelogram ---
	{
		ApiClass cls;
		cls.name = "RelativeParallelogram";
		cls.methods.push_back({"resolveThreePoints", "instance", "()", 1});
		cls.methods.push_back({"resolveFourCorners", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getPath", "instance", "()", 1});
		cls.methods.push_back({"resetToPerpendicular", "instance", "()", 1});
		cls.staticMethods.push_back({"getInternalCoordForPoint", "static", "()", 1});
		cls.staticMethods.push_back({"getPointForInternalCoord", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- RelativePoint ---
	{
		ApiClass cls;
		cls.name = "RelativePoint";
		cls.methods.push_back({"resolve", "instance", "()", 1});
		cls.methods.push_back({"moveToAbsolute", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"isDynamic", "instance", "()", 1});
		cls.methods.push_back({"resolve", "instance", "()", 2});
		cls.methods.push_back({"references", "instance", "()", 1});
		cls.methods.push_back({"isRecursive", "instance", "()", 1});
		cls.methods.push_back({"isDynamic", "instance", "()", 2});
		cls.methods.push_back({"moveToAbsolute", "instance", "()", 2});
		cls.methods.push_back({"getExpression", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 2});
		cls.methods.push_back({"resolveThreePoints", "instance", "()", 1});
		cls.methods.push_back({"resolveFourCorners", "instance", "()", 1});
		cls.methods.push_back({"getBounds", "instance", "()", 1});
		cls.methods.push_back({"getPath", "instance", "()", 1});
		cls.methods.push_back({"resetToPerpendicular", "instance", "()", 1});
		cls.staticMethods.push_back({"getInternalCoordForPoint", "static", "()", 1});
		cls.staticMethods.push_back({"getPointForInternalCoord", "static", "()", 1});
		cls.staticMethods.push_back({"getBoundingBox", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Result ---
	{
		ApiClass cls;
		cls.name = "Result";
		cls.methods.push_back({"wasOk", "instance", "()", 1});
		cls.methods.push_back({"failed", "instance", "()", 1});
		cls.methods.push_back({"getErrorMessage", "instance", "()", 1});
		cls.methods.push_back({"fail", "instance", "()", 1});
		cls.methods.push_back({"ok", "instance", "()", 1});
		cls.methods.push_back({"hashCode", "instance", "()", 1});
		cls.methods.push_back({"length", "instance", "()", 1});
		cls.methods.push_back({"append", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 1});
		cls.methods.push_back({"equalsIgnoreCase", "instance", "(String)", 1});
		cls.methods.push_back({"equalsIgnoreCase", "instance", "(char *)", 2});
		cls.methods.push_back({"compare", "instance", "(String)", 1});
		cls.methods.push_back({"compare", "instance", "(char *)", 2});
		cls.methods.push_back({"compareIgnoreCase", "instance", "(String)", 1});
		cls.methods.push_back({"compareIgnoreCase", "instance", "(char *)", 2});
		cls.methods.push_back({"compareNatural", "instance", "()", 1});
		cls.methods.push_back({"startsWith", "instance", "(StringRef)", 1});
		cls.methods.push_back({"startsWithIgnoreCase", "instance", "(StringRef)", 1});
		cls.methods.push_back({"endsWith", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"containsIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"containsWholeWord", "instance", "()", 1});
		cls.methods.push_back({"containsWholeWordIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"indexOfWholeWord", "instance", "()", 1});
		cls.methods.push_back({"indexOfWholeWordIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"containsAnyOf", "instance", "()", 1});
		cls.methods.push_back({"containsOnly", "instance", "()", 1});
		cls.methods.push_back({"containsNonWhitespaceChars", "instance", "()", 1});
		cls.methods.push_back({"matchesWildcard", "instance", "()", 1});
		cls.methods.push_back({"indexOfAnyOf", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "(StringRef)", 1});
		cls.methods.push_back({"indexOf", "instance", "(int, StringRef)", 2});
		cls.methods.push_back({"indexOfIgnoreCase", "instance", "(StringRef)", 1});
		cls.methods.push_back({"lastIndexOf", "instance", "()", 1});
		cls.methods.push_back({"lastIndexOfIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"lastIndexOfAnyOf", "instance", "()", 1});
		cls.methods.push_back({"substring", "instance", "(int, int)", 1});
		cls.methods.push_back({"substring", "instance", "(int)", 2});
		cls.methods.push_back({"dropLastCharacters", "instance", "()", 1});
		cls.methods.push_back({"getLastCharacters", "instance", "()", 1});
		cls.methods.push_back({"fromFirstOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"fromLastOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"upToFirstOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"upToLastOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"trimEnd", "instance", "()", 1});
		cls.methods.push_back({"trimCharactersAtStart", "instance", "()", 1});
		cls.methods.push_back({"trimCharactersAtEnd", "instance", "()", 1});
		cls.methods.push_back({"toUpperCase", "instance", "()", 1});
		cls.methods.push_back({"toLowerCase", "instance", "()", 1});
		cls.methods.push_back({"replaceSection", "instance", "()", 1});
		cls.methods.push_back({"replace", "instance", "()", 1});
		cls.methods.push_back({"replaceCharacters", "instance", "()", 1});
		cls.methods.push_back({"retainCharacters", "instance", "()", 1});
		cls.methods.push_back({"removeCharacters", "instance", "()", 1});
		cls.methods.push_back({"initialSectionContainingOnly", "instance", "()", 1});
		cls.methods.push_back({"initialSectionNotContaining", "instance", "()", 1});
		cls.methods.push_back({"isQuotedString", "instance", "()", 1});
		cls.methods.push_back({"unquoted", "instance", "()", 1});
		cls.methods.push_back({"quoted", "instance", "()", 1});
		cls.methods.push_back({"repeatedString", "instance", "()", 1});
		cls.methods.push_back({"paddedLeft", "instance", "()", 1});
		cls.methods.push_back({"paddedRight", "instance", "()", 1});
		cls.methods.push_back({"getIntValue", "instance", "()", 1});
		cls.methods.push_back({"getTrailingIntValue", "instance", "()", 1});
		cls.methods.push_back({"getFloatValue", "instance", "()", 1});
		cls.methods.push_back({"getDoubleValue", "instance", "()", 1});
		cls.methods.push_back({"getHexValue32", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"toUTF8", "instance", "()", 1});
		cls.methods.push_back({"getAddress", "instance", "()", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getAllKeys", "instance", "()", 1});
		cls.methods.push_back({"getAllValues", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "(int)", 1});
		cls.methods.push_back({"remove", "instance", "(String)", 2});
		cls.methods.push_back({"setIgnoresCase", "instance", "()", 1});
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 2});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 2});
		cls.methods.push_back({"length", "instance", "()", 2});
		cls.methods.push_back({"size", "instance", "()", 2});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 2});
		cls.methods.push_back({"indexOf", "instance", "()", 3});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 2});
		cls.methods.push_back({"addArray", "instance", "(StringArray, int, int)", 2});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"remove", "instance", "()", 3});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 2});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- ScopedLock ---
	{
		ApiClass cls;
		cls.name = "ScopedLock";
		cls.methods.push_back({"isLocked", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ScopedTryLock ---
	{
		ApiClass cls;
		cls.name = "ScopedTryLock";
		cls.methods.push_back({"isLocked", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ScopedUnlock ---
	{
		ApiClass cls;
		cls.name = "ScopedUnlock";
		cls.methods.push_back({"isLocked", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- SettableTooltipClient ---
	{
		ApiClass cls;
		cls.name = "SettableTooltipClient";
		cls.methods.push_back({"setButtonText", "instance", "()", 1});
		cls.methods.push_back({"getButtonText", "instance", "()", 1});
		cls.methods.push_back({"isDown", "instance", "()", 1});
		cls.methods.push_back({"isOver", "instance", "()", 1});
		cls.methods.push_back({"setToggleState", "instance", "()", 1});
		cls.methods.push_back({"setToggleState", "instance", "(bool, bool)", 2});
		cls.methods.push_back({"getToggleState", "instance", "()", 1});
		cls.methods.push_back({"getToggleStateValue", "instance", "()", 1});
		cls.methods.push_back({"setClickingTogglesState", "instance", "()", 1});
		cls.methods.push_back({"getClickingTogglesState", "instance", "()", 1});
		cls.methods.push_back({"setRadioGroupId", "instance", "()", 1});
		cls.methods.push_back({"getRadioGroupId", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"triggerClick", "instance", "()", 1});
		cls.methods.push_back({"setCommandToTrigger", "instance", "()", 1});
		cls.methods.push_back({"getCommandID", "instance", "()", 1});
		cls.methods.push_back({"addShortcut", "instance", "()", 1});
		cls.methods.push_back({"clearShortcuts", "instance", "()", 1});
		cls.methods.push_back({"isRegisteredForShortcut", "instance", "()", 1});
		cls.methods.push_back({"setRepeatSpeed", "instance", "()", 1});
		cls.methods.push_back({"setTriggeredOnMouseDown", "instance", "()", 1});
		cls.methods.push_back({"getMillisecondsSinceButtonDown", "instance", "()", 1});
		cls.methods.push_back({"setTooltip", "instance", "()", 1});
		cls.methods.push_back({"getTooltip", "instance", "()", 1});
		cls.methods.push_back({"setConnectedEdges", "instance", "()", 1});
		cls.methods.push_back({"getConnectedEdgeFlags", "instance", "()", 1});
		cls.methods.push_back({"isConnectedOnLeft", "instance", "()", 1});
		cls.methods.push_back({"isConnectedOnRight", "instance", "()", 1});
		cls.methods.push_back({"isConnectedOnTop", "instance", "()", 1});
		cls.methods.push_back({"isConnectedOnBottom", "instance", "()", 1});
		cls.methods.push_back({"setState", "instance", "()", 1});
		cls.methods.push_back({"setEditableText", "instance", "()", 1});
		cls.methods.push_back({"isTextEditable", "instance", "()", 1});
		cls.methods.push_back({"setJustificationType", "instance", "()", 1});
		cls.methods.push_back({"getJustificationType", "instance", "()", 1});
		cls.methods.push_back({"addItem", "instance", "()", 1});
		cls.methods.push_back({"addItemList", "instance", "()", 1});
		cls.methods.push_back({"addSeparator", "instance", "()", 1});
		cls.methods.push_back({"addSectionHeading", "instance", "()", 1});
		cls.methods.push_back({"setItemEnabled", "instance", "()", 1});
		cls.methods.push_back({"isItemEnabled", "instance", "()", 1});
		cls.methods.push_back({"changeItemText", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"getNumItems", "instance", "()", 1});
		cls.methods.push_back({"getItemText", "instance", "()", 1});
		cls.methods.push_back({"getItemId", "instance", "()", 1});
		cls.methods.push_back({"indexOfItemId", "instance", "()", 1});
		cls.methods.push_back({"getSelectedId", "instance", "()", 1});
		cls.methods.push_back({"getSelectedIdAsValue", "instance", "()", 1});
		cls.methods.push_back({"setSelectedId", "instance", "(int, NotificationType)", 1});
		cls.methods.push_back({"getSelectedItemIndex", "instance", "()", 1});
		cls.methods.push_back({"setSelectedItemIndex", "instance", "(int, NotificationType)", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"showEditor", "instance", "()", 1});
		cls.methods.push_back({"showPopup", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 2});
		cls.methods.push_back({"removeListener", "instance", "()", 2});
		cls.methods.push_back({"setTextWhenNothingSelected", "instance", "()", 1});
		cls.methods.push_back({"getTextWhenNothingSelected", "instance", "()", 1});
		cls.methods.push_back({"setTextWhenNoChoicesAvailable", "instance", "()", 1});
		cls.methods.push_back({"setTooltip", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- String ---
	{
		ApiClass cls;
		cls.name = "String";
		cls.methods.push_back({"hashCode", "instance", "()", 1});
		cls.methods.push_back({"length", "instance", "()", 1});
		cls.methods.push_back({"append", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 1});
		cls.methods.push_back({"equalsIgnoreCase", "instance", "(String)", 1});
		cls.methods.push_back({"equalsIgnoreCase", "instance", "(char *)", 2});
		cls.methods.push_back({"compare", "instance", "(String)", 1});
		cls.methods.push_back({"compare", "instance", "(char *)", 2});
		cls.methods.push_back({"compareIgnoreCase", "instance", "(String)", 1});
		cls.methods.push_back({"compareIgnoreCase", "instance", "(char *)", 2});
		cls.methods.push_back({"compareNatural", "instance", "()", 1});
		cls.methods.push_back({"startsWith", "instance", "(StringRef)", 1});
		cls.methods.push_back({"startsWithIgnoreCase", "instance", "(StringRef)", 1});
		cls.methods.push_back({"endsWith", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"containsIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"containsWholeWord", "instance", "()", 1});
		cls.methods.push_back({"containsWholeWordIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"indexOfWholeWord", "instance", "()", 1});
		cls.methods.push_back({"indexOfWholeWordIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"containsAnyOf", "instance", "()", 1});
		cls.methods.push_back({"containsOnly", "instance", "()", 1});
		cls.methods.push_back({"containsNonWhitespaceChars", "instance", "()", 1});
		cls.methods.push_back({"matchesWildcard", "instance", "()", 1});
		cls.methods.push_back({"indexOfAnyOf", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "(StringRef)", 1});
		cls.methods.push_back({"indexOf", "instance", "(int, StringRef)", 2});
		cls.methods.push_back({"indexOfIgnoreCase", "instance", "(StringRef)", 1});
		cls.methods.push_back({"lastIndexOf", "instance", "()", 1});
		cls.methods.push_back({"lastIndexOfIgnoreCase", "instance", "()", 1});
		cls.methods.push_back({"lastIndexOfAnyOf", "instance", "()", 1});
		cls.methods.push_back({"substring", "instance", "(int, int)", 1});
		cls.methods.push_back({"substring", "instance", "(int)", 2});
		cls.methods.push_back({"dropLastCharacters", "instance", "()", 1});
		cls.methods.push_back({"getLastCharacters", "instance", "()", 1});
		cls.methods.push_back({"fromFirstOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"fromLastOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"upToFirstOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"upToLastOccurrenceOf", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"trimEnd", "instance", "()", 1});
		cls.methods.push_back({"trimCharactersAtStart", "instance", "()", 1});
		cls.methods.push_back({"trimCharactersAtEnd", "instance", "()", 1});
		cls.methods.push_back({"toUpperCase", "instance", "()", 1});
		cls.methods.push_back({"toLowerCase", "instance", "()", 1});
		cls.methods.push_back({"replaceSection", "instance", "()", 1});
		cls.methods.push_back({"replace", "instance", "()", 1});
		cls.methods.push_back({"replaceCharacters", "instance", "()", 1});
		cls.methods.push_back({"retainCharacters", "instance", "()", 1});
		cls.methods.push_back({"removeCharacters", "instance", "()", 1});
		cls.methods.push_back({"initialSectionContainingOnly", "instance", "()", 1});
		cls.methods.push_back({"initialSectionNotContaining", "instance", "()", 1});
		cls.methods.push_back({"isQuotedString", "instance", "()", 1});
		cls.methods.push_back({"unquoted", "instance", "()", 1});
		cls.methods.push_back({"quoted", "instance", "()", 1});
		cls.methods.push_back({"repeatedString", "instance", "()", 1});
		cls.methods.push_back({"paddedLeft", "instance", "()", 1});
		cls.methods.push_back({"paddedRight", "instance", "()", 1});
		cls.methods.push_back({"getIntValue", "instance", "()", 1});
		cls.methods.push_back({"getTrailingIntValue", "instance", "()", 1});
		cls.methods.push_back({"getFloatValue", "instance", "()", 1});
		cls.methods.push_back({"getDoubleValue", "instance", "()", 1});
		cls.methods.push_back({"getHexValue32", "instance", "()", 1});
		cls.methods.push_back({"swapWith", "instance", "()", 1});
		cls.methods.push_back({"toUTF8", "instance", "()", 1});
		cls.methods.push_back({"getAddress", "instance", "()", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getAllKeys", "instance", "()", 1});
		cls.methods.push_back({"getAllValues", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "(int)", 1});
		cls.methods.push_back({"remove", "instance", "(String)", 2});
		cls.methods.push_back({"setIgnoresCase", "instance", "()", 1});
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 2});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 2});
		cls.methods.push_back({"length", "instance", "()", 2});
		cls.methods.push_back({"size", "instance", "()", 2});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 2});
		cls.methods.push_back({"indexOf", "instance", "()", 3});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 2});
		cls.methods.push_back({"addArray", "instance", "(StringArray, int, int)", 2});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"remove", "instance", "()", 3});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 2});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 2});
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "(bool)", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "(bool)", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- StringPairArray ---
	{
		ApiClass cls;
		cls.name = "StringPairArray";
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"getAllKeys", "instance", "()", 1});
		cls.methods.push_back({"getAllValues", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 2});
		cls.methods.push_back({"setIgnoresCase", "instance", "()", 1});
		cls.methods.push_back({"getDescription", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"isNotEmpty", "instance", "()", 1});
		cls.methods.push_back({"length", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 2});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 2});
		cls.methods.push_back({"addArray", "instance", "()", 2});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 2});
		cls.methods.push_back({"remove", "instance", "()", 3});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 2});
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "()", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "(bool)", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- StringRef ---
	{
		ApiClass cls;
		cls.name = "StringRef";
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
        cls.methods.push_back({"isNotEmpty", "instance", "()", 1});
        cls.methods.push_back({"length", "instance", "()", 1});
		cls.methods.push_back({"size", "instance", "()", 1});
		cls.methods.push_back({"get", "instance", "()", 1});
		cls.methods.push_back({"contains", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getReference", "instance", "()", 1});
		cls.methods.push_back({"add", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "()", 1});
		cls.methods.push_back({"addIfNotAlreadyThere", "instance", "()", 1});
		cls.methods.push_back({"set", "instance", "()", 1});
		cls.methods.push_back({"addArray", "instance", "(StringArray, int, int)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, bool)", 1});
		cls.methods.push_back({"addTokens", "instance", "(StringRef, StringRef, StringRef)", 2});
		cls.methods.push_back({"addLines", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"remove", "instance", "()", 1});
		cls.methods.push_back({"removeString", "instance", "()", 1});
		cls.methods.push_back({"removeRange", "instance", "()", 1});
		cls.methods.push_back({"removeDuplicates", "instance", "()", 1});
		cls.methods.push_back({"removeEmptyStrings", "instance", "()", 1});
		cls.methods.push_back({"move", "instance", "()", 1});
		cls.methods.push_back({"trim", "instance", "()", 1});
		cls.methods.push_back({"appendNumbersToDuplicates", "instance", "()", 1});
		cls.methods.push_back({"joinIntoString", "instance", "()", 1});
		cls.methods.push_back({"sort", "instance", "()", 1});
		cls.methods.push_back({"minimiseStorageOverheads", "instance", "()", 1});
		cls.methods.push_back({"toMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"getYear", "instance", "()", 1});
		cls.methods.push_back({"getMonth", "instance", "()", 1});
		cls.methods.push_back({"getMonthName", "instance", "(bool)", 1});
		cls.methods.push_back({"getDayOfMonth", "instance", "()", 1});
		cls.methods.push_back({"getDayOfWeek", "instance", "()", 1});
		cls.methods.push_back({"getDayOfYear", "instance", "()", 1});
		cls.methods.push_back({"getWeekdayName", "instance", "(bool)", 1});
		cls.methods.push_back({"getHours", "instance", "()", 1});
		cls.methods.push_back({"isAfternoon", "instance", "()", 1});
		cls.methods.push_back({"getHoursInAmPmFormat", "instance", "()", 1});
		cls.methods.push_back({"getMinutes", "instance", "()", 1});
		cls.methods.push_back({"getSeconds", "instance", "()", 1});
		cls.methods.push_back({"getMilliseconds", "instance", "()", 1});
		cls.methods.push_back({"isDaylightSavingTime", "instance", "()", 1});
		cls.methods.push_back({"getTimeZone", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"formatted", "instance", "()", 1});
		cls.methods.push_back({"setSystemTimeToThisTime", "instance", "()", 1});
		cls.staticMethods.push_back({"getCurrentTime", "static", "()", 1});
		cls.staticMethods.push_back({"currentTimeMillis", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getMillisecondCounterHiRes", "static", "()", 1});
		cls.staticMethods.push_back({"waitForMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getApproximateMillisecondCounter", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicks", "static", "()", 1});
		cls.staticMethods.push_back({"getHighResolutionTicksPerSecond", "static", "()", 1});
		cls.staticMethods.push_back({"highResolutionTicksToSeconds", "static", "()", 1});
		cls.staticMethods.push_back({"secondsToHighResolutionTicks", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- SystemStats ---
	{
		ApiClass cls;
		cls.name = "SystemStats";
		cls.staticMethods.push_back({"getOperatingSystemName", "static", "()", 1});
		cls.staticMethods.push_back({"getOperatingSystemType", "static", "()", 1});
		cls.staticMethods.push_back({"getDeviceDescription", "static", "()", 1});
		cls.staticMethods.push_back({"getDeviceManufacturer", "static", "()", 1});
		cls.staticMethods.push_back({"isOperatingSystem64Bit", "static", "()", 1});
		cls.staticMethods.push_back({"getMemorySizeInMegabytes", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuVendor", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuModel", "static", "()", 1});
		cls.staticMethods.push_back({"getCpuSpeedInMegahertz", "static", "()", 1});
		cls.staticMethods.push_back({"getLogonName", "static", "()", 1});
		cls.staticMethods.push_back({"getFullUserName", "static", "()", 1});
		cls.staticMethods.push_back({"getComputerName", "static", "()", 1});
		cls.staticMethods.push_back({"getUserLanguage", "static", "()", 1});
		cls.staticMethods.push_back({"getUserRegion", "static", "()", 1});
		cls.staticMethods.push_back({"getDisplayLanguage", "static", "()", 1});
		cls.staticMethods.push_back({"getPageSize", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- TextButton ---
	{
		ApiClass cls;
		cls.name = "TextButton";
		cls.methods.push_back({"setMultiLine", "instance", "()", 1});
		cls.methods.push_back({"isMultiLine", "instance", "()", 1});
		cls.methods.push_back({"setReturnKeyStartsNewLine", "instance", "()", 1});
		cls.methods.push_back({"getReturnKeyStartsNewLine", "instance", "()", 1});
		cls.methods.push_back({"setTabKeyUsedAsCharacter", "instance", "()", 1});
		cls.methods.push_back({"isTabKeyUsedAsCharacter", "instance", "()", 1});
		cls.methods.push_back({"setEscapeAndReturnKeysConsumed", "instance", "()", 1});
		cls.methods.push_back({"setReadOnly", "instance", "()", 1});
		cls.methods.push_back({"isReadOnly", "instance", "()", 1});
		cls.methods.push_back({"setCaretVisible", "instance", "()", 1});
		cls.methods.push_back({"isCaretVisible", "instance", "()", 1});
		cls.methods.push_back({"setScrollbarsShown", "instance", "()", 1});
		cls.methods.push_back({"areScrollbarsShown", "instance", "()", 1});
		cls.methods.push_back({"setPasswordCharacter", "instance", "()", 1});
		cls.methods.push_back({"getPasswordCharacter", "instance", "()", 1});
		cls.methods.push_back({"setPopupMenuEnabled", "instance", "()", 1});
		cls.methods.push_back({"isPopupMenuEnabled", "instance", "()", 1});
		cls.methods.push_back({"isPopupMenuCurrentlyActive", "instance", "()", 1});
		cls.methods.push_back({"setFont", "instance", "()", 1});
		cls.methods.push_back({"applyFontToAllText", "instance", "()", 1});
		cls.methods.push_back({"getFont", "instance", "()", 1});
		cls.methods.push_back({"setSelectAllWhenFocused", "instance", "()", 1});
		cls.methods.push_back({"setTextToShowWhenEmpty", "instance", "()", 1});
		cls.methods.push_back({"setScrollBarThickness", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"getTextInRange", "instance", "()", 1});
		cls.methods.push_back({"isEmpty", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getTextValue", "instance", "()", 1});
		cls.methods.push_back({"insertTextAtCaret", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"cut", "instance", "()", 1});
		cls.methods.push_back({"copy", "instance", "()", 1});
		cls.methods.push_back({"paste", "instance", "()", 1});
		cls.methods.push_back({"getCaretPosition", "instance", "()", 1});
		cls.methods.push_back({"setCaretPosition", "instance", "()", 1});
		cls.methods.push_back({"scrollEditorToPositionCaret", "instance", "()", 1});
		cls.methods.push_back({"getCaretRectangle", "instance", "()", 1});
		cls.methods.push_back({"setHighlightedRegion", "instance", "()", 1});
		cls.methods.push_back({"getHighlightedRegion", "instance", "()", 1});
		cls.methods.push_back({"getHighlightedText", "instance", "()", 1});
		cls.methods.push_back({"getTextIndexAt", "instance", "()", 1});
		cls.methods.push_back({"getTextIndexAt", "instance", "()", 2});
		cls.methods.push_back({"getTotalNumChars", "instance", "()", 1});
		cls.methods.push_back({"getTextWidth", "instance", "()", 1});
		cls.methods.push_back({"setIndents", "instance", "()", 1});
		cls.methods.push_back({"setBorder", "instance", "()", 1});
		cls.methods.push_back({"getBorder", "instance", "()", 1});
		cls.methods.push_back({"setScrollToShowCursor", "instance", "()", 1});
		cls.methods.push_back({"moveCaretToEnd", "instance", "()", 1});
		cls.methods.push_back({"moveCaretLeft", "instance", "()", 1});
		cls.methods.push_back({"moveCaretRight", "instance", "()", 1});
		cls.methods.push_back({"moveCaretUp", "instance", "()", 1});
		cls.methods.push_back({"moveCaretDown", "instance", "()", 1});
		cls.methods.push_back({"pageUp", "instance", "()", 1});
		cls.methods.push_back({"pageDown", "instance", "()", 1});
		cls.methods.push_back({"scrollDown", "instance", "()", 1});
		cls.methods.push_back({"scrollUp", "instance", "()", 1});
		cls.methods.push_back({"moveCaretToTop", "instance", "()", 1});
		cls.methods.push_back({"moveCaretToStartOfLine", "instance", "()", 1});
		cls.methods.push_back({"moveCaretToEnd", "instance", "(bool)", 2});
		cls.methods.push_back({"moveCaretToEndOfLine", "instance", "()", 1});
		cls.methods.push_back({"deleteBackwards", "instance", "()", 1});
		cls.methods.push_back({"deleteForwards", "instance", "()", 1});
		cls.methods.push_back({"copyToClipboard", "instance", "()", 1});
		cls.methods.push_back({"cutToClipboard", "instance", "()", 1});
		cls.methods.push_back({"pasteFromClipboard", "instance", "()", 1});
		cls.methods.push_back({"selectAll", "instance", "()", 1});
		cls.methods.push_back({"undo", "instance", "()", 1});
		cls.methods.push_back({"redo", "instance", "()", 1});
		cls.methods.push_back({"addPopupMenuItems", "instance", "()", 1});
		cls.methods.push_back({"setInputFilter", "instance", "()", 1});
		cls.methods.push_back({"setInputRestrictions", "instance", "()", 1});
		cls.methods.push_back({"redo", "instance", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- Thread ---
	{
		ApiClass cls;
		cls.name = "Thread";
		cls.methods.push_back({"setThreadFunction", "instance", "()", 1});
		cls.methods.push_back({"startThread", "instance", "()", 1});
		cls.methods.push_back({"startThread", "instance", "(int)", 2});
		cls.methods.push_back({"isThreadRunning", "instance", "()", 1});
		cls.methods.push_back({"signalThreadShouldExit", "instance", "()", 1});
		cls.methods.push_back({"threadShoudExit", "instance", "()", 1});
		cls.methods.push_back({"waitForThreadToExit", "instance", "()", 1});
		cls.methods.push_back({"setPriority", "instance", "(int)", 1});
		cls.methods.push_back({"setAffinityMask", "instance", "()", 1});
		cls.methods.push_back({"wait", "instance", "()", 1});
		cls.methods.push_back({"notify", "instance", "()", 1});
		cls.methods.push_back({"getThreadId", "instance", "()", 1});
		cls.methods.push_back({"getThreadName", "instance", "()", 1});
		cls.methods.push_back({"enter", "instance", "()", 1});
		cls.methods.push_back({"tryEnter", "instance", "()", 1});
		cls.methods.push_back({"exit", "instance", "()", 1});
		cls.methods.push_back({"isLocked", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Timer ---
	{
		ApiClass cls;
		cls.name = "Timer";
		cls.methods.push_back({"setCallback", "instance", "()", 1});
		cls.methods.push_back({"startTimer", "instance", "()", 1});
		cls.methods.push_back({"stopTimer", "instance", "()", 1});
		cls.methods.push_back({"isTimerRunning", "instance", "()", 1});
		cls.methods.push_back({"getTimerInterval", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 2});
		cls.methods.push_back({"isWellFormed", "instance", "()", 1});
		cls.methods.push_back({"getDomain", "instance", "()", 1});
		cls.methods.push_back({"getSubPath", "instance", "()", 1});
		cls.methods.push_back({"getScheme", "instance", "()", 1});
		cls.methods.push_back({"withNewSubPath", "instance", "()", 1});
		cls.methods.push_back({"withParameter", "instance", "(String, String)", 1});
		cls.methods.push_back({"withFileToUpload", "instance", "()", 1});
		cls.methods.push_back({"withPOSTData", "instance", "(String)", 1});
		cls.methods.push_back({"withPOSTData", "instance", "(MemoryBlock)", 2});
		cls.methods.push_back({"getPostData", "instance", "()", 1});
		cls.methods.push_back({"launchInDefaultBrowser", "instance", "()", 1});
		cls.methods.push_back({"isProbablyAWebsiteURL", "instance", "()", 1});
		cls.methods.push_back({"isProbablyAnEmailAddress", "instance", "()", 1});
		cls.methods.push_back({"readEntireTextStream", "instance", "(bool)", 1});
		cls.methods.push_back({"readEntireTextStreamComplex", "instance", "(bool, String, String, int, String)", 1});
		cls.methods.push_back({"readEntireBinaryStream", "instance", "()", 1});
		cls.methods.push_back({"addEscapeChars", "instance", "()", 1});
		cls.methods.push_back({"removeEscapeChars", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Typeface ---
	{
		ApiClass cls;
		cls.name = "Typeface";
		cls.methods.push_back({"getName", "instance", "()", 1});
		cls.methods.push_back({"getStyle", "instance", "()", 1});
		cls.methods.push_back({"isSuitableForFont", "instance", "()", 1});
		cls.methods.push_back({"getAscent", "instance", "()", 1});
		cls.methods.push_back({"getDescent", "instance", "()", 1});
		cls.methods.push_back({"getHeightToPointsFactor", "instance", "()", 1});
		cls.methods.push_back({"getStringWidth", "instance", "()", 1});
		cls.methods.push_back({"getGlyphPositions", "instance", "()", 1});
		cls.methods.push_back({"getOutlineForGlyph", "instance", "()", 1});
		cls.methods.push_back({"getEdgeTableForGlyph", "instance", "()", 1});
		cls.methods.push_back({"isHinted", "instance", "()", 1});
		cls.methods.push_back({"applyVerticalHintingTransform", "instance", "()", 1});
		cls.staticMethods.push_back({"createSystemTypefaceFor", "static", "(Font)", 1});
		cls.staticMethods.push_back({"createSystemTypefaceFor", "static", "(void *, size_t)", 2});
		cls.staticMethods.push_back({"setTypefaceCacheSize", "static", "()", 1});
		cls.staticMethods.push_back({"clearTypefaceCache", "static", "()", 1});
		cls.staticMethods.push_back({"scanFolderForFonts", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- URL ---
	{
		ApiClass cls;
		cls.name = "URL";
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 2});
		cls.methods.push_back({"isWellFormed", "instance", "()", 1});
		cls.methods.push_back({"getDomain", "instance", "()", 1});
		cls.methods.push_back({"getSubPath", "instance", "()", 1});
		cls.methods.push_back({"getScheme", "instance", "()", 1});
		cls.methods.push_back({"withNewSubPath", "instance", "()", 1});
		cls.methods.push_back({"withParameter", "instance", "(String, String)", 1});
		cls.methods.push_back({"withFileToUpload", "instance", "()", 1});
		cls.methods.push_back({"withPOSTData", "instance", "(String)", 1});
		cls.methods.push_back({"withPOSTData", "instance", "(MemoryBlock)", 2});
		cls.methods.push_back({"getPostData", "instance", "()", 1});
		cls.methods.push_back({"launchInDefaultBrowser", "instance", "()", 1});
		cls.methods.push_back({"isProbablyAWebsiteURL", "instance", "()", 1});
		cls.methods.push_back({"isProbablyAnEmailAddress", "instance", "()", 1});
		cls.methods.push_back({"readEntireTextStream", "instance", "(bool)", 1});
		cls.methods.push_back({"readEntireTextStreamComplex", "instance", "(bool, String, String, int, String)", 1});
		cls.methods.push_back({"readEntireBinaryStream", "instance", "()", 1});
		cls.methods.push_back({"addEscapeChars", "instance", "()", 1});
		cls.methods.push_back({"removeEscapeChars", "instance", "()", 1});
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 3});
		cls.methods.push_back({"setValue", "instance", "()", 1});
		cls.methods.push_back({"referTo", "instance", "()", 1});
		cls.methods.push_back({"refersToSameSourceAs", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"getValueSource", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- Value ---
	{
		ApiClass cls;
		cls.name = "Value";
		cls.methods.push_back({"getValue", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 1});
		cls.methods.push_back({"setValue", "instance", "()", 1});
		cls.methods.push_back({"referTo", "instance", "()", 1});
		cls.methods.push_back({"refersToSameSourceAs", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"getValueSource", "instance", "()", 1});
		cls.methods.push_back({"toString", "instance", "()", 2});
		cls.staticMethods.push_back({"isValidIdentifier", "static", "()", 1});
		cls.staticMethods.push_back({"isEquivalentTo", "static", "()", 1});
		cls.staticMethods.push_back({"isValid", "static", "()", 1});
		cls.staticMethods.push_back({"createCopy", "static", "()", 1});
		cls.staticMethods.push_back({"getType", "static", "()", 1});
		cls.staticMethods.push_back({"hasType", "static", "()", 1});
		cls.staticMethods.push_back({"getProperty", "static", "(Identifier, var)", 1});
		cls.staticMethods.push_back({"getProperty", "static", "(Identifier)", 2});
		cls.staticMethods.push_back({"setProperty", "static", "()", 1});
		cls.staticMethods.push_back({"hasProperty", "static", "()", 1});
		cls.staticMethods.push_back({"removeProperty", "static", "()", 1});
		cls.staticMethods.push_back({"removeAllProperties", "static", "()", 1});
		cls.staticMethods.push_back({"getNumProperties", "static", "()", 1});
		cls.staticMethods.push_back({"getPropertyName", "static", "()", 1});
		cls.staticMethods.push_back({"getNumChildren", "static", "()", 1});
		cls.staticMethods.push_back({"getChild", "static", "()", 1});
		cls.staticMethods.push_back({"getChildWithName", "static", "()", 1});
		cls.staticMethods.push_back({"getOrCreateChildWithName", "static", "()", 1});
		cls.staticMethods.push_back({"getChildWithProperty", "static", "()", 1});
		cls.staticMethods.push_back({"addChild", "static", "()", 1});
		cls.staticMethods.push_back({"addChild", "static", "(ValueTree, int, UndoManager *)", 2});
		cls.staticMethods.push_back({"addChild", "static", "(ValueTree, UndoManager *)", 3});
		cls.staticMethods.push_back({"removeChild", "static", "(ValueTree, UndoManager *)", 1});
		cls.staticMethods.push_back({"removeChild", "static", "(int, UndoManager *)", 2});
		cls.staticMethods.push_back({"removeAllChildren", "static", "()", 1});
		cls.staticMethods.push_back({"moveChild", "static", "()", 1});
		cls.staticMethods.push_back({"isAChildOf", "static", "()", 1});
		cls.staticMethods.push_back({"indexOf", "static", "()", 1});
		cls.staticMethods.push_back({"getParent", "static", "()", 1});
		cls.staticMethods.push_back({"getSibling", "static", "()", 1});
		cls.staticMethods.push_back({"createXml", "static", "()", 1});
		cls.staticMethods.push_back({"toXmlString", "static", "()", 1});
		cls.staticMethods.push_back({"writeToStream", "static", "()", 1});
		cls.staticMethods.push_back({"addListener", "static", "()", 1});
		cls.staticMethods.push_back({"removeListener", "static", "()", 1});
		cls.staticMethods.push_back({"sendPropertyChangeMessage", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ValueTree ---
	{
		ApiClass cls;
		cls.name = "ValueTree";
		cls.methods.push_back({"isEquivalentTo", "instance", "()", 1});
		cls.methods.push_back({"isValid", "instance", "()", 1});
		cls.methods.push_back({"createCopy", "instance", "()", 1});
		cls.methods.push_back({"getType", "instance", "()", 1});
		cls.methods.push_back({"hasType", "instance", "()", 1});
		cls.methods.push_back({"getProperty", "instance", "(Identifier, var)", 1});
		cls.methods.push_back({"getProperty", "instance", "(Identifier)", 2});
		cls.methods.push_back({"setProperty", "instance", "()", 1});
		cls.methods.push_back({"hasProperty", "instance", "()", 1});
		cls.methods.push_back({"removeProperty", "instance", "()", 1});
		cls.methods.push_back({"removeAllProperties", "instance", "()", 1});
		cls.methods.push_back({"getNumProperties", "instance", "()", 1});
		cls.methods.push_back({"getPropertyName", "instance", "()", 1});
		cls.methods.push_back({"getNumChildren", "instance", "()", 1});
		cls.methods.push_back({"getChild", "instance", "()", 1});
		cls.methods.push_back({"getChildWithName", "instance", "()", 1});
		cls.methods.push_back({"getOrCreateChildWithName", "instance", "()", 1});
		cls.methods.push_back({"getChildWithProperty", "instance", "()", 1});
		cls.methods.push_back({"addChild", "instance", "()", 1});
		cls.methods.push_back({"addChild", "instance", "(ValueTree, int, UndoManager *)", 2});
		cls.methods.push_back({"addChild", "instance", "(ValueTree, UndoManager *)", 3});
		cls.methods.push_back({"removeChild", "instance", "(ValueTree, UndoManager *)", 1});
		cls.methods.push_back({"removeChild", "instance", "(int, UndoManager *)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"moveChild", "instance", "()", 1});
		cls.methods.push_back({"isAChildOf", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getParent", "instance", "()", 1});
		cls.methods.push_back({"getSibling", "instance", "()", 1});
		cls.methods.push_back({"createXml", "instance", "()", 1});
		cls.methods.push_back({"toXmlString", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"sendPropertyChangeMessage", "instance", "()", 1});
		cls.methods.push_back({"isEquivalentTo", "instance", "()", 2});
		cls.methods.push_back({"createDocument", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 2});
		cls.methods.push_back({"writeToFile", "instance", "()", 1});
		cls.methods.push_back({"getTagName", "instance", "()", 1});
		cls.methods.push_back({"getNamespace", "instance", "()", 1});
		cls.methods.push_back({"getTagNameWithoutNamespace", "instance", "()", 1});
		cls.methods.push_back({"hasTagName", "instance", "()", 1});
		cls.methods.push_back({"hasTagNameIgnoringNamespace", "instance", "()", 1});
		cls.methods.push_back({"getNumAttributes", "instance", "()", 1});
		cls.methods.push_back({"getAttributeName", "instance", "()", 1});
		cls.methods.push_back({"getAttributeValue", "instance", "()", 1});
		cls.methods.push_back({"hasAttribute", "instance", "()", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef)", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef, String)", 2});
		cls.methods.push_back({"compareAttribute", "instance", "()", 1});
		cls.methods.push_back({"compareAttribute", "instance", "(StringRef, StringRef, bool)", 2});
		cls.methods.push_back({"getIntAttribute", "instance", "()", 1});
		cls.methods.push_back({"getDoubleAttribute", "instance", "()", 1});
		cls.methods.push_back({"getBoolAttribute", "instance", "()", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, String)", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, int)", 2});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, double)", 3});
		cls.methods.push_back({"removeAttribute", "instance", "()", 1});
		cls.methods.push_back({"removeAllAttributes", "instance", "()", 1});
		cls.methods.push_back({"getFirstChildElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElementWithTagName", "instance", "()", 1});
		cls.methods.push_back({"getNumChildElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElement", "instance", "()", 1});
		cls.methods.push_back({"getChildByName", "instance", "()", 1});
		cls.methods.push_back({"getChildByAttribute", "instance", "()", 1});
		cls.methods.push_back({"addChildElement", "instance", "()", 1});
		cls.methods.push_back({"insertChildElement", "instance", "()", 1});
		cls.methods.push_back({"prependChildElement", "instance", "()", 1});
		cls.methods.push_back({"createNewChildElement", "instance", "()", 1});
		cls.methods.push_back({"replaceChildElement", "instance", "()", 1});
		cls.methods.push_back({"removeChildElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElements", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElementsWithTagName", "instance", "()", 1});
		cls.methods.push_back({"containsChildElement", "instance", "()", 1});
		cls.methods.push_back({"findParentElementOf", "instance", "()", 1});
		cls.methods.push_back({"isTextElement", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getAllSubText", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 1});
		cls.methods.push_back({"addTextElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllTextElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 2});
		cls.staticMethods.push_back({"createTextElement", "static", "()", 1});
		cls.staticMethods.push_back({"getDocumentElement", "static", "()", 1});
		cls.staticMethods.push_back({"getLastParseError", "static", "()", 1});
		cls.staticMethods.push_back({"setInputSource", "static", "()", 1});
		cls.staticMethods.push_back({"setEmptyTextElementsIgnored", "static", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- WavAudioFormat ---
	{
		ApiClass cls;
		cls.name = "WavAudioFormat";
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"createWriterFor", "instance", "()", 1});
		cls.methods.push_back({"replaceMetadataInFile", "instance", "()", 1});
		cls.methods.push_back({"createBWAVMetadata", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 2});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"canHandleFile", "instance", "()", 2});
		cls.methods.push_back({"createReaderFor", "instance", "()", 2});
		cls.methods.push_back({"createWriterFor", "instance", "()", 2});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"estimateOggFileQuality", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 3});
		cls.methods.push_back({"canHandleFile", "instance", "()", 3});
		cls.methods.push_back({"createReaderFor", "instance", "()", 3});
		cls.methods.push_back({"createWriterFor", "instance", "()", 3});
		cls.methods.push_back({"isCompressed", "instance", "()", 2});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 2});
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 4});
		cls.methods.push_back({"canDoStereo", "instance", "()", 4});
		cls.methods.push_back({"canDoMono", "instance", "()", 4});
		cls.methods.push_back({"isCompressed", "instance", "()", 3});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 3});
		cls.methods.push_back({"canDoMono", "instance", "()", 5});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 4});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- XmlDocument ---
	{
		ApiClass cls;
		cls.name = "XmlDocument";
		cls.methods.push_back({"getDocumentElement", "instance", "()", 1});
		cls.methods.push_back({"getLastParseError", "instance", "()", 1});
		cls.methods.push_back({"setInputSource", "instance", "()", 1});
		cls.methods.push_back({"setEmptyTextElementsIgnored", "instance", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- XmlElement ---
	{
		ApiClass cls;
        cls.name = "XmlElement";
		cls.methods.push_back({"isEquivalentTo", "instance", "()", 1});
		cls.methods.push_back({"createDocument", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"writeToFile", "instance", "()", 1});
		cls.methods.push_back({"getTagName", "instance", "()", 1});
		cls.methods.push_back({"getNamespace", "instance", "()", 1});
		cls.methods.push_back({"getTagNameWithoutNamespace", "instance", "()", 1});
		cls.methods.push_back({"hasTagName", "instance", "()", 1});
		cls.methods.push_back({"hasTagNameIgnoringNamespace", "instance", "()", 1});
		cls.methods.push_back({"getNumAttributes", "instance", "()", 1});
		cls.methods.push_back({"getAttributeName", "instance", "()", 1});
		cls.methods.push_back({"getAttributeValue", "instance", "()", 1});
		cls.methods.push_back({"hasAttribute", "instance", "()", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef)", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef, String)", 2});
		cls.methods.push_back({"compareAttribute", "instance", "()", 1});
		cls.methods.push_back({"compareAttribute", "instance", "(StringRef, StringRef, bool)", 2});
		cls.methods.push_back({"getIntAttribute", "instance", "()", 1});
		cls.methods.push_back({"getDoubleAttribute", "instance", "()", 1});
		cls.methods.push_back({"getBoolAttribute", "instance", "()", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, String)", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, int)", 2});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, double)", 3});
		cls.methods.push_back({"removeAttribute", "instance", "()", 1});
		cls.methods.push_back({"removeAllAttributes", "instance", "()", 1});
		cls.methods.push_back({"getFirstChildElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElementWithTagName", "instance", "()", 1});
		cls.methods.push_back({"getNumChildElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElement", "instance", "()", 1});
		cls.methods.push_back({"getChildByName", "instance", "()", 1});
		cls.methods.push_back({"getChildByAttribute", "instance", "()", 1});
		cls.methods.push_back({"addChildElement", "instance", "()", 1});
		cls.methods.push_back({"insertChildElement", "instance", "()", 1});
		cls.methods.push_back({"prependChildElement", "instance", "()", 1});
		cls.methods.push_back({"createNewChildElement", "instance", "()", 1});
		cls.methods.push_back({"replaceChildElement", "instance", "()", 1});
		cls.methods.push_back({"removeChildElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElements", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElementsWithTagName", "instance", "()", 1});
		cls.methods.push_back({"containsChildElement", "instance", "()", 1});
		cls.methods.push_back({"findParentElementOf", "instance", "()", 1});
		cls.methods.push_back({"isTextElement", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getAllSubText", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 1});
		cls.methods.push_back({"addTextElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllTextElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 2});
		cls.staticMethods.push_back({"createTextElement", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- ZipFile ---
	{
		ApiClass cls;
		cls.name = "ZipFile";
		cls.methods.push_back({"getNumEntries", "instance", "()", 1});
		cls.methods.push_back({"getIndexOfFileName", "instance", "()", 1});
		cls.methods.push_back({"getEntry", "instance", "(int)", 1});
		cls.methods.push_back({"getEntry", "instance", "()", 2});
		cls.methods.push_back({"sortEntriesByFilename", "instance", "()", 1});
		cls.methods.push_back({"createStreamForEntry", "instance", "(int)", 1});
		cls.methods.push_back({"createStreamForEntry", "instance", "()", 2});
		cls.methods.push_back({"uncompressTo", "instance", "()", 1});
		cls.methods.push_back({"uncompressEntry", "instance", "(int, File, bool)", 1});
		cls.methods.push_back({"readEntireStreamAsString", "instance", "()", 1});
		cls.methods.push_back({"readIntoMemoryBlock", "instance", "(MemoryBlock, ssize_t)", 1});
		cls.methods.push_back({"getTotalLength", "instance", "()", 1});
		cls.methods.push_back({"getPosition", "instance", "()", 1});
		cls.methods.push_back({"setPosition", "instance", "()", 1});
		cls.methods.push_back({"isExhausted", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- int64 ---
	{
		ApiClass cls;
		cls.name = "int64";
		cls.methods.push_back({"getFormatName", "instance", "()", 1});
		cls.methods.push_back({"read", "instance", "(int * *, int, int64, int, bool)", 1});
		cls.methods.push_back({"read", "instance", "(AudioSampleBuffer *, int, int, int64, bool, bool)", 2});
		cls.methods.push_back({"readMaxLevels", "instance", "(int64, int64, float, float, float, float)", 1});
		cls.methods.push_back({"searchForLevel", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 2});
		cls.methods.push_back({"writeFromAudioReader", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSource", "instance", "()", 1});
		cls.methods.push_back({"writeFromAudioSampleBuffer", "instance", "()", 1});
		cls.methods.push_back({"getSampleRate", "instance", "()", 1});
		cls.methods.push_back({"getNumChannels", "instance", "()", 1});
		cls.methods.push_back({"getBitsPerSample", "instance", "()", 1});
		cls.methods.push_back({"isFloatingPoint", "instance", "()", 1});
		cls.methods.push_back({"getFormatName", "instance", "()", 3});
		cls.methods.push_back({"getFileExtensions", "instance", "()", 1});
		cls.methods.push_back({"canHandleFile", "instance", "()", 1});
		cls.methods.push_back({"canDoStereo", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 1});
		cls.methods.push_back({"isCompressed", "instance", "()", 1});
		cls.methods.push_back({"getQualityOptions", "instance", "()", 1});
		cls.methods.push_back({"canDoMono", "instance", "()", 2});
		cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
		cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
		cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
		cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
		cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
		cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
		cls.methods.push_back({"createReaderFor", "instance", "()", 1});
		cls.methods.push_back({"clear", "instance", "()", 1});
		cls.methods.push_back({"loadThumb", "instance", "()", 1});
		cls.methods.push_back({"storeThumb", "instance", "()", 1});
		cls.methods.push_back({"removeThumb", "instance", "()", 1});
		cls.methods.push_back({"readFromStream", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"getTimeSliceThread", "instance", "()", 1});
		cls.methods.push_back({"getCurrentPosition", "instance", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- juce ---
	{
		ApiClass cls;
		cls.name = "juce";
		cls.staticMethods.push_back({"double_Pi", "static", "()", 1});
		cls.staticMethods.push_back({"float_Pi", "static", "()", 1});
		classMap[cls.name] = cls;
	}

	// --- var ---
	{
		ApiClass cls;
		cls.name = "var";
		cls.methods.push_back({"isEquivalentTo", "instance", "()", 1});
		cls.methods.push_back({"isValid", "instance", "()", 1});
		cls.methods.push_back({"createCopy", "instance", "()", 1});
		cls.methods.push_back({"getType", "instance", "()", 1});
		cls.methods.push_back({"hasType", "instance", "()", 1});
		cls.methods.push_back({"getProperty", "instance", "(Identifier, var)", 1});
		cls.methods.push_back({"getProperty", "instance", "(Identifier)", 2});
		cls.methods.push_back({"setProperty", "instance", "()", 1});
		cls.methods.push_back({"hasProperty", "instance", "()", 1});
		cls.methods.push_back({"removeProperty", "instance", "()", 1});
		cls.methods.push_back({"removeAllProperties", "instance", "()", 1});
		cls.methods.push_back({"getNumProperties", "instance", "()", 1});
		cls.methods.push_back({"getPropertyName", "instance", "()", 1});
		cls.methods.push_back({"getNumChildren", "instance", "()", 1});
		cls.methods.push_back({"getChild", "instance", "()", 1});
		cls.methods.push_back({"getChildWithName", "instance", "()", 1});
		cls.methods.push_back({"getOrCreateChildWithName", "instance", "()", 1});
		cls.methods.push_back({"getChildWithProperty", "instance", "()", 1});
		cls.methods.push_back({"addChild", "instance", "()", 1});
		cls.methods.push_back({"addChild", "instance", "(ValueTree, int, UndoManager *)", 2});
		cls.methods.push_back({"addChild", "instance", "(ValueTree, UndoManager *)", 3});
		cls.methods.push_back({"removeChild", "instance", "(ValueTree, UndoManager *)", 1});
		cls.methods.push_back({"removeChild", "instance", "(int, UndoManager *)", 2});
		cls.methods.push_back({"removeAllChildren", "instance", "()", 1});
		cls.methods.push_back({"moveChild", "instance", "()", 1});
		cls.methods.push_back({"isAChildOf", "instance", "()", 1});
		cls.methods.push_back({"indexOf", "instance", "()", 1});
		cls.methods.push_back({"getParent", "instance", "()", 1});
		cls.methods.push_back({"getSibling", "instance", "()", 1});
		cls.methods.push_back({"createXml", "instance", "()", 1});
		cls.methods.push_back({"toXmlString", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 1});
		cls.methods.push_back({"addListener", "instance", "()", 1});
		cls.methods.push_back({"removeListener", "instance", "()", 1});
		cls.methods.push_back({"sendPropertyChangeMessage", "instance", "()", 1});
		cls.methods.push_back({"isEquivalentTo", "instance", "()", 2});
		cls.methods.push_back({"createDocument", "instance", "()", 1});
		cls.methods.push_back({"writeToStream", "instance", "()", 2});
		cls.methods.push_back({"writeToFile", "instance", "()", 1});
		cls.methods.push_back({"getTagName", "instance", "()", 1});
		cls.methods.push_back({"getNamespace", "instance", "()", 1});
		cls.methods.push_back({"getTagNameWithoutNamespace", "instance", "()", 1});
		cls.methods.push_back({"hasTagName", "instance", "()", 1});
		cls.methods.push_back({"hasTagNameIgnoringNamespace", "instance", "()", 1});
		cls.methods.push_back({"getNumAttributes", "instance", "()", 1});
		cls.methods.push_back({"getAttributeName", "instance", "()", 1});
		cls.methods.push_back({"getAttributeValue", "instance", "()", 1});
		cls.methods.push_back({"hasAttribute", "instance", "()", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef)", 1});
		cls.methods.push_back({"getStringAttribute", "instance", "(StringRef, String)", 2});
		cls.methods.push_back({"compareAttribute", "instance", "()", 1});
		cls.methods.push_back({"compareAttribute", "instance", "(StringRef, StringRef, bool)", 2});
		cls.methods.push_back({"getIntAttribute", "instance", "()", 1});
		cls.methods.push_back({"getDoubleAttribute", "instance", "()", 1});
		cls.methods.push_back({"getBoolAttribute", "instance", "()", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, String)", 1});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, int)", 2});
		cls.methods.push_back({"setAttribute", "instance", "(Identifier, double)", 3});
		cls.methods.push_back({"removeAttribute", "instance", "()", 1});
		cls.methods.push_back({"removeAllAttributes", "instance", "()", 1});
		cls.methods.push_back({"getFirstChildElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElement", "instance", "()", 1});
		cls.methods.push_back({"getNextElementWithTagName", "instance", "()", 1});
		cls.methods.push_back({"getNumChildElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElement", "instance", "()", 1});
		cls.methods.push_back({"getChildByName", "instance", "()", 1});
		cls.methods.push_back({"getChildByAttribute", "instance", "()", 1});
		cls.methods.push_back({"addChildElement", "instance", "()", 1});
		cls.methods.push_back({"insertChildElement", "instance", "()", 1});
		cls.methods.push_back({"prependChildElement", "instance", "()", 1});
		cls.methods.push_back({"createNewChildElement", "instance", "()", 1});
		cls.methods.push_back({"replaceChildElement", "instance", "()", 1});
		cls.methods.push_back({"removeChildElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElements", "instance", "()", 1});
		cls.methods.push_back({"deleteAllChildElementsWithTagName", "instance", "()", 1});
		cls.methods.push_back({"containsChildElement", "instance", "()", 1});
		cls.methods.push_back({"findParentElementOf", "instance", "()", 1});
		cls.methods.push_back({"isTextElement", "instance", "()", 1});
		cls.methods.push_back({"getText", "instance", "()", 1});
		cls.methods.push_back({"setText", "instance", "()", 1});
		cls.methods.push_back({"getAllSubText", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 1});
		cls.methods.push_back({"addTextElement", "instance", "()", 1});
		cls.methods.push_back({"deleteAllTextElements", "instance", "()", 1});
		cls.methods.push_back({"getChildElementAllSubText", "instance", "()", 2});
		cls.staticMethods.push_back({"createTextElement", "static", "()", 1});
		cls.staticMethods.push_back({"getDocumentElement", "static", "()", 1});
		cls.staticMethods.push_back({"getLastParseError", "static", "()", 1});
		cls.staticMethods.push_back({"setInputSource", "static", "()", 1});
		cls.staticMethods.push_back({"setEmptyTextElementsIgnored", "static", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 1});
		cls.staticMethods.push_back({"parseXML", "static", "()", 2});
		classMap[cls.name] = cls;
	}

	// --- modulator ---
	{
		ApiClass cls;
		cls.name = "modulator";
		cls.methods.push_back({"getComponent", "instance", "()", 1});
		cls.methods.push_back({"getLuaName", "instance", "()", 1});
        cls.methods.push_back({"getMaxMapped", "instance", "()", 1});
        cls.methods.push_back({"getMaxMappedInt", "instance", "()", 1});
        cls.methods.push_back({"getMaxModulatorValue", "instance", "()", 1});
        cls.methods.push_back({"getMaxModulatorValueInt", "instance", "()", 1});
        cls.methods.push_back({"getMaxNonMapped", "instance", "()", 1});
        cls.methods.push_back({"getMaxNonMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getMidiMessage", "instance", "()", 1});
		cls.methods.push_back({"getMidiMessage", "instance", "(CtrlrMIDIDeviceType)", 2});
		cls.methods.push_back({"getMinMapped", "instance", "()", 1});
		cls.methods.push_back({"getMinMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getMinModulatorValue", "instance", "()", 1});
		cls.methods.push_back({"getMinModulatorValueInt", "instance", "()", 1});
		cls.methods.push_back({"getMinNonMapped", "instance", "()", 1});
		cls.methods.push_back({"getMinNonMappedInt", "instance", "()", 1});
		cls.methods.push_back({"getModulatorName", "instance", "()", 1});
        cls.methods.push_back({"getModulatorValue", "instance", "()", 1});
        cls.methods.push_back({"getModulatorValueInt", "instance", "()", 1});
        cls.methods.push_back({"getName", "instance", "()", 1});
        cls.methods.push_back({"getRestoreState", "instance", "()", 1});
        cls.methods.push_back({"getValue", "instance", "()", 1});
        cls.methods.push_back({"getValueInt", "instance", "()", 1});
        cls.methods.push_back({"getValueMapped", "instance", "()", 1});
        cls.methods.push_back({"getValueMappedInt", "instance", "()", 1});
        cls.methods.push_back({"getValueNonMapped", "instance", "()", 1});
        cls.methods.push_back({"getValueNonMappedInt", "instance", "()", 1});
        cls.methods.push_back({"getVstIndex", "instance", "()", 1});
        cls.methods.push_back({"isRestoring", "instance", "()", 1});
        cls.methods.push_back({"setModulatorValue", "instance", "(int, bool, bool, bool)", 1});
        cls.methods.push_back({"setRestoreState", "instance", "(bool)", 1});
		cls.methods.push_back({"setValue", "instance", "(int, bool)", 1});
		cls.methods.push_back({"setValue", "instance", "(int, bool, bool)", 2});
		cls.methods.push_back({"setValueMapped", "instance", "(int, bool, bool)", 1});
		cls.methods.push_back({"setValueMapped", "instance", "(int, bool, bool)", 2});
		cls.methods.push_back({"setValueNonMapped", "instance", "(int, bool, bool)", 1});
		classMap[cls.name] = cls;
	}

	// --- utils ---
	{
		ApiClass cls;
		cls.name = "utils";
        cls.staticMethods.push_back({"askForTextInputWindow", "static", "(String, String, String, String, bool, String, String)", 1});
        cls.staticMethods.push_back({"base64_decode", "static", "(String)", 1});
        cls.staticMethods.push_back({"base64_encode", "static", "(String)", 1});
        cls.staticMethods.push_back({"get16bitSigned", "static", "()", 1});
        cls.staticMethods.push_back({"get8bitSigned", "static", "()", 1});
        cls.staticMethods.push_back({"getDirectoryWindow", "static", "(String, File)", 1});
        cls.staticMethods.push_back({"getMidiInputDevices", "static", "()", 1});
        cls.staticMethods.push_back({"getMidiOutputDevices", "static", "()", 1});
        cls.staticMethods.push_back({"getPi", "static", "()", 1});
        cls.staticMethods.push_back({"getVersionMajor", "static", "()", 1});
        cls.staticMethods.push_back({"getVersionMinor", "static", "()", 1});
        cls.staticMethods.push_back({"getVersionRevision", "static", "()", 1});
        cls.staticMethods.push_back({"getVersionString", "static", "()", 1});
        cls.staticMethods.push_back({"infoWindow", "static", "(String, String)", 1});
        cls.staticMethods.push_back({"openFileWindow", "static", "(String, File, String, bool)", 1});
        cls.staticMethods.push_back({"openMultipleFilesWindow", "static", "(String, File, String, bool, table)", 1});
        cls.staticMethods.push_back({"packDsiData", "static", "()", 1});
        cls.staticMethods.push_back({"questionWindow", "static", "(String, String, String, String)", 1});
        cls.staticMethods.push_back({"saveFileWindow", "static", "(String, File, String, bool)", 1});
        cls.staticMethods.push_back({"unpackDsiData", "static", "()", 1});
        cls.staticMethods.push_back({"warnWindow", "static", "(String, String)", 1});
		cls.staticMethods.push_back({"questionWindowAsync", "static", "()", 1});
		cls.staticMethods.push_back({"askForTextInputWindowAsync", "static", "()", 1});
        cls.staticMethods.push_back({"colourPicker", "static", "(Component*, Component*, Component*, Colour, bool, function)", 1});
        cls.staticMethods.push_back({"colorPicker", "static", "(Component*, Component*, Component*, Colour, bool, function)", 1});
        cls.staticMethods.push_back({"colourSelector", "static", "(Component*, Component*, Component*, Colour, bool, function)", 1});
        cls.staticMethods.push_back({"colorSelector", "static", "(Component*, Component*, Component*, Colour, bool, function)", 1});

		classMap[cls.name] = cls;
	}

	// --- MemoryBlock ---
	{
		ApiClass cls;
		cls.name = "MemoryBlock";
		cls.constructor.push_back({"MemoryBlock", "constructor", "()", 0});
		cls.constructor.push_back({"MemoryBlock", "constructor", "(size, true=fillwith 0)", 1});
		cls.constructor.push_back({"MemoryBlock", "constructor", "(otherMemoryBlock)", 2});
		cls.constructor.push_back({"MemoryBlock", "constructor", "(hex string)", 3});
		cls.constructor.push_back({"MemoryBlock", "constructor", "(table)", 4});
		cls.methods.push_back({"compressGzip", "instance", "()", 1});
		cls.methods.push_back({"compressZlib", "instance", "()", 1});
		cls.methods.push_back({"createFromTable", "instance", "(table)", 1});
		cls.methods.push_back({"decompressGzip", "instance", "()", 1});
		cls.methods.push_back({"decompressZlib", "instance", "()", 1});
		cls.methods.push_back({"ensureSize", "instance", "()", 1});
		cls.methods.push_back({"fillWith", "instance", "()", 1});
        cls.methods.push_back({"fromBase64Encoding", "instance", "()", 1});
        cls.methods.push_back({"getBitRange", "instance", "(int, int)", 1});
        cls.methods.push_back({"getByte", "instance", "(int)", 1});
        cls.methods.push_back({"getData", "instance", "()", 1});
        cls.methods.push_back({"getRawAddress", "instance", "(MemoryBlock::getData())", 1});
        cls.methods.push_back({"getRange", "instance", "(int, int)", 1});
		cls.methods.push_back({"getSize", "instance", "()", 1});
		cls.methods.push_back({"insert", "instance", "(MemoryBlock, int)", 1});
		cls.methods.push_back({"insert", "instance", "(MemoryBlock, int, int)", 2});
		cls.methods.push_back({"insertIntoTable", "instance", "(table)", 1});
		cls.methods.push_back({"loadFromHexString", "instance", "(String hex)", 1});
		cls.methods.push_back({"pushLString", "instance", "()", 1});
		cls.methods.push_back({"removeSection", "instance", "(int, int)", 1});
		cls.methods.push_back({"replaceWith", "instance", "(MemoryBlock)", 1});
		cls.methods.push_back({"setBitRange", "instance", "(int, int, int)", 1});
        cls.methods.push_back({"setByte", "instance", "(int, uint8)", 1});
        cls.methods.push_back({"setSize", "instance", "()", 1});
        cls.methods.push_back({"swapWith", "instance", "()", 1});
        cls.methods.push_back({"toBase64Encoding", "instance", "()", 1});
        cls.methods.push_back({"toBinarySafeString", "instance", "()", 1});
        cls.methods.push_back({"toBinaryString", "instance", "(lua_State)", 1});
        cls.methods.push_back({"toHexString", "instance", "(int groupSize)", 1});
        cls.methods.push_back({"toLuaString", "instance", "()", 1});
        cls.methods.push_back({"toLuaTable", "instance", "(table)", 1});
        cls.methods.push_back({"toRawString", "instance", "()", 1});
        cls.methods.push_back({"toString", "instance", "()", 1});
        cls.methods.push_back({"toStringNoTerminator", "instance", "()", 1});
		cls.methods.push_back({"toStringWithNulls", "instance", "()", 1});
		cls.staticMethods.push_back({"fromLuaBinaryString", "static", "(table)", 1});
		cls.staticMethods.push_back({"fromLuaString", "static", "(String)", 1});
		cls.staticMethods.push_back({"fromLuaString", "static", "(function, String)", 2});
		cls.staticMethods.push_back({"fromLuaStringToAscii", "static", "(String)", 1});
		cls.staticMethods.push_back({"fromLuaStringToAscii", "static", "(function, String)", 2});
		cls.staticMethods.push_back({"fromLuaTable", "static", "(table)", 1});
		cls.staticMethods.push_back({"copyFrom", "static", "(MemoryBlock source, int start, int size)", 1});
		cls.staticMethods.push_back({"copyTo", "static", "(MemoryBlock dest, int start, int size)", 1});
		classMap[cls.name] = cls;
	}

	// --- AlertWindow ---
	{
		ApiClass cls;
		cls.name = "AlertWindow";
		cls.constructor.push_back({"AlertWindow", "constructor", "(String,String,Icon)", 0});
		cls.methods.push_back({"addButton", "instance", "()", 1});
		cls.methods.push_back({"addComboBox", "instance", "()", 1});
		cls.methods.push_back({"addCustomComponent", "instance", "()", 1});
		cls.methods.push_back({"addProgressBarComponent", "instance", "()", 1});
		cls.methods.push_back({"addTextBlock", "instance", "()", 1});
        cls.methods.push_back({"addTextEditor", "instance", "()", 1});
        cls.methods.push_back({"containsAnyExtraComponents", "instance", "()", 1});
        cls.methods.push_back({"exitModalState", "instance", "()", 1});
        cls.methods.push_back({"getAlertType", "instance", "()", 1});
        cls.methods.push_back({"getComboBoxComponent", "instance", "()", 1});
        cls.methods.push_back({"getCustomComponent", "instance", "()", 1});
        cls.methods.push_back({"getNumButtons", "instance", "()", 1});
        cls.methods.push_back({"getNumCustomComponents", "instance", "()", 1});
        cls.methods.push_back({"getTextEditor", "instance", "()", 1});
        cls.methods.push_back({"getTextEditorContents", "instance", "()", 1});
        cls.methods.push_back({"removeCustomComponent", "instance", "()", 1});
        cls.methods.push_back({"runModalLoop", "instance", "()", 1});
        cls.methods.push_back({"setEscapeKeyCancels", "instance", "()", 1});
        cls.methods.push_back({"setMessage", "instance", "()", 1});
        cls.methods.push_back({"setModalHandler", "instance", "(table)", 1});
        cls.methods.push_back({"triggerButtonClick", "instance", "()", 1});
        cls.staticMethods.push_back({"queryText", "static", "(AlertIconType, String, String, String, String, String, String, bool, table)", 1});
        cls.staticMethods.push_back({"showMessageBox", "static", "(AlertIconType, String, String, String)", 1});
        cls.staticMethods.push_back({"showMessageBoxAsync", "static", "(AlertIconType, String, String, String)", 1});
        cls.staticMethods.push_back({"showNativeDialogBox", "static", "(String, String, bool)", 1});
        cls.staticMethods.push_back({"showOkCancelBox", "static", "(AlertIconType, String, String, String, String)", 1});
        cls.staticMethods.push_back({"showYesNoCancelBox", "static", "(AlertIconType, String, String, String, String, String)", 1});
        classMap[cls.name] = cls;
	}

	// --- BubbleMessageComponent ---
	{
		ApiClass cls;
		cls.name = "BubbleMessageComponent";
		cls.methods.push_back({"getContentSize", "instance", "(int, int)", 1});
		cls.methods.push_back({"showAt", "instance", "(Rectangle<int>, AttributedString, int, bool, bool)", 1});
		cls.methods.push_back({"showAt", "instance", "(Rectangle<int>, String, int, bool, bool)", 2});
		cls.methods.push_back({"showAt", "instance", "(Component*, AttributedString, int, bool, bool)", 3});
		cls.methods.push_back({"showAt", "instance", "(Component*, String, int, bool, bool)", 4});
		classMap[cls.name] = cls;
	}

	// --- AudioFormatManager ---
	{
		ApiClass cls;
        cls.name = "AudioFormatManager";
        cls.methods.push_back({"createReaderFor", "instance", "()", 1});
        cls.methods.push_back({"findFormatForFileExtension", "instance", "()", 1});
        cls.methods.push_back({"getDefaultFormat", "instance", "()", 1});
        cls.methods.push_back({"getKnownFormat", "instance", "()", 1});
        cls.methods.push_back({"getNumKnownFormats", "instance", "()", 1});
        cls.methods.push_back({"getWildcardForAllFormats", "instance", "()", 1});
        cls.methods.push_back({"registerBasicFormats", "instance", "()", 1});
        classMap[cls.name] = cls;
	}

	// --- PopupMenu ---
    {
        ApiClass cls;
        cls.name = "PopupMenu";
        cls.methods.push_back({"addColouredItem", "instance", "()", 1});
        cls.methods.push_back({"addColumnBreak", "instance", "()", 1});
		cls.methods.push_back({"addItem", "instance", "(int, String, bool, bool, Image)", 1});
		cls.methods.push_back({"addItem", "instance", "(int, String, bool, bool)", 2});
		cls.methods.push_back({"addSectionHeader", "instance", "()", 1});
        cls.methods.push_back({"addSeparator", "instance", "()", 1});
        cls.methods.push_back({"addSubMenu", "instance", "(String, LPopupMenu, bool, Image, bool, int)", 1});
        cls.methods.push_back({"clear", "instance", "()", 1});
        cls.methods.push_back({"getNumItems", "instance", "()", 1});
		cls.methods.push_back({"show", "instance", "(int, int, int, int)", 1});
		cls.methods.push_back({"show", "instance", "(int)", 2});
		cls.methods.push_back({"showAt", "instance", "(Component*, int)", 1});
		cls.methods.push_back({"showAt", "instance", "(Rectangle<int>, int)", 2});
		cls.methods.push_back({"showAsync", "instance", "(Component,Height, function callback)", 1});
		cls.methods.push_back({"showAtAsync", "instance", "(Component,Height, function callback)", 1});
		cls.methods.push_back({"showAtAsync", "instance", "(Rectangle,Height, function callback)", 2});

		classMap[cls.name] = cls;
	}

	// --- RelativeCoordinate ---
	{
		ApiClass cls;
		cls.name = "RelativeCoordinate";
		cls.methods.push_back({"getExpression", "instance", "()", 1});
		cls.methods.push_back({"isDynamic", "instance", "()", 1});
		cls.methods.push_back({"isRecursive", "instance", "()", 1});
        cls.methods.push_back({"moveToAbsolute", "instance", "()", 1});
        cls.methods.push_back({"resolve", "instance", "()", 1});
        cls.methods.push_back({"toString", "instance", "()", 1});
        classMap[cls.name] = cls;
	}

	// --- ThreadWithProgressWindow ---
	{
		ApiClass cls;
		cls.name = "ThreadWithProgressWindow";
		cls.methods.push_back({"runThread", "instance", "()", 1});
        cls.methods.push_back({"setProgress", "instance", "(double)", 1});
        cls.methods.push_back({"setStatusMessage", "instance", "(String)", 1});
        cls.methods.push_back({"setThreadFunction", "instance", "(table)", 1});
        cls.methods.push_back({"wait", "instance", "()", 1});
        classMap[cls.name] = cls;
	}
	// --- ColourSelector ---
	{
		ApiClass cls;
		cls.name = "ColourSelector";
		cls.methods.push_back({"getCurrentColour", "instance", "()", 1});
		cls.methods.push_back({"setCurrentColour", "instance", "(Colour)", 1});
		cls.methods.push_back({"getNumSwatches", "instance", "()", 1});
		cls.methods.push_back({"getSwatchColour", "instance", "(int)", 1});
		cls.methods.push_back({"setSwatchColour", "instance", "(int, Colour)", 1});
		cls.methods.push_back({"addChangeListener", "instance", "(ChangeListener*)", 1});
		cls.methods.push_back({"removeChangeListener", "instance", "(ChangeListener*)", 1});
		classMap[cls.name] = cls;
	}
}