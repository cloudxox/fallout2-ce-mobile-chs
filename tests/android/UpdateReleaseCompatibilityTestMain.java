package com.alexbatalov.fallout2ce;

public final class UpdateReleaseCompatibilityTestMain {
    private UpdateReleaseCompatibilityTestMain() {
    }

    public static void main(String[] args) {
        if (UpdateRelease.versionCode("v1.3.0-mobile.12-chs.1") != 1030012) {
            throw new AssertionError("CHS release suffix must not hide the update");
        }
        if (UpdateRelease.versionCode("v1.3.0-mobile.13-chs.2") != 1030013) {
            throw new AssertionError("next CHS release version");
        }
        if (!"cloudxox/fallout2-ce-mobile-chs".equals(UpdateRelease.RELEASE_REPOSITORY)) {
            throw new AssertionError("updates must use this fork's releases");
        }
        System.out.println("UpdateReleaseCompatibilityTestMain: ok");
    }
}
