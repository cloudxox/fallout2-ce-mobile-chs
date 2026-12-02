package com.alexbatalov.fallout2ce;

import static org.junit.Assert.assertEquals;

import org.junit.Test;

public class AppLanguageTest {
    @Test
    public void gameLanguagesChooseAppLocales() {
        assertEquals("en", AppLanguage.tagForGameLanguage("english"));
        assertEquals("zh-CN", AppLanguage.tagForGameLanguage("chinese"));
        assertEquals("zh-CN", AppLanguage.tagForGameLanguage("chs"));
        assertEquals("zh-CN", AppLanguage.tagForGameLanguage("zh-Hans"));
        assertEquals("zh-TW", AppLanguage.tagForGameLanguage("cht"));
        assertEquals("zh-TW", AppLanguage.tagForGameLanguage("traditional-chinese"));
        assertEquals("zh-TW", AppLanguage.tagForGameLanguage("zh-Hant"));
    }

    @Test
    public void uiFontMatchesTheChineseScript() {
        assertEquals("ce.dat/fonts/cjk/NotoSansSC.ttf", AppLanguage.uiFontAssetForLanguageTag("zh-CN"));
        assertEquals("ce.dat/fonts/cjk/NotoSansTC.ttf", AppLanguage.uiFontAssetForLanguageTag("zh-TW"));
        assertEquals("ce.dat/fonts/cjk/NotoSansTC.ttf", AppLanguage.uiFontAssetForLanguageTag("zh-HK"));
        assertEquals("ce.dat/fonts/PTM55FT.ttf", AppLanguage.uiFontAssetForLanguageTag("en"));
    }
}
