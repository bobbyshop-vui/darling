// Build with Darling's guest compiler:
//   guest-cc.sh -o /tmp/nstablecolumn-resizing-mask-contract \
//       tests/src/nstablecolumn_resizing_mask_contract.m \
//       -framework AppKit -framework Foundation
// Run in the guest:
//   darling shell /Volumes/SystemRoot/tmp/nstablecolumn-resizing-mask-contract
#import <AppKit/AppKit.h>
#import <Foundation/NSKeyedArchiver.h>
#include <stdio.h>

static int checkCondition(BOOL condition, const char *message) {
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        return 1;
    }
    return 0;
}

@interface LegacyColumnCoder : NSCoder {
    BOOL _legacyResizable;
}
- (instancetype) initWithLegacyResizable: (BOOL) resizable;
@end

@implementation LegacyColumnCoder
- (instancetype) initWithLegacyResizable: (BOOL) resizable {
    _legacyResizable = resizable;
    return self;
}
- (BOOL) allowsKeyedCoding { return YES; }
- (BOOL) containsValueForKey: (NSString *) key {
    return [key isEqualToString: @"NSIsResizeable"];
}
- (id) decodeObjectForKey: (NSString *) key { (void) key; return nil; }
- (float) decodeFloatForKey: (NSString *) key { (void) key; return 0; }
- (BOOL) decodeBoolForKey: (NSString *) key {
    return [key isEqualToString: @"NSIsResizeable"] && _legacyResizable;
}
@end

@interface ResizingMaskDispatchColumn : NSTableColumn {
    NSUInteger _observedMask;
}
- (NSUInteger) observedMask;
@end

@implementation ResizingMaskDispatchColumn
- (NSUInteger) observedMask { return _observedMask; }
- (void) setResizingMask: (NSUInteger) mask {
    _observedMask = mask;
    [super setResizingMask: mask];
}
@end

static int checkArchiveRoundTrip(NSUInteger mask) {
    NSTableColumn *column = [[NSTableColumn alloc] initWithIdentifier: @"value"];
    [column setResizingMask: mask];
    NSData *data = [NSKeyedArchiver archivedDataWithRootObject: column];
    NSTableColumn *decoded = [NSKeyedUnarchiver unarchiveObjectWithData: data];
    int failed = checkCondition(decoded != nil, "keyed archive decodes the column");
    if (decoded) {
        failed |= checkCondition([decoded resizingMask] == mask,
                        "keyed archive preserves the complete resizing mask");
        failed |= checkCondition([decoded isResizable] ==
                                ((mask & NSTableColumnUserResizingMask) != 0),
                        "decoded isResizable follows the user-resizing bit");
    }
    [column release];
    return failed;
}

int main(void) {
    int failed = 0;
    const NSUInteger both = NSTableColumnUserResizingMask |
                            NSTableColumnAutoresizingMask;
    NSTableColumn *column = [[NSTableColumn alloc] initWithIdentifier: @"value"];
    failed |= checkCondition([column resizingMask] == both,
                    "new columns default to user and automatic resizing");
    failed |= checkCondition([column isResizable], "new columns are user resizable");

    const NSUInteger masks[] = {
        NSTableColumnNoResizing,
        NSTableColumnAutoresizingMask,
        NSTableColumnUserResizingMask,
        both,
    };
    for (NSUInteger i = 0; i < sizeof(masks) / sizeof(masks[0]); ++i) {
        [column setResizingMask: masks[i]];
        failed |= checkCondition([column resizingMask] == masks[i],
                        "resizingMask retains each documented bit combination");
        failed |= checkCondition([column isResizable] ==
                                ((masks[i] & NSTableColumnUserResizingMask) != 0),
                        "isResizable is determined by the user-resizing bit");
        failed |= checkArchiveRoundTrip(masks[i]);
    }
    [column release];

    ResizingMaskDispatchColumn *legacy = [[ResizingMaskDispatchColumn alloc]
            initWithIdentifier: @"dispatch"];
    [legacy setResizable: YES];
    failed |= checkCondition([legacy observedMask] == both,
                    "legacy YES dynamically sets both resizing bits");
    [legacy setResizable: NO];
    failed |= checkCondition([legacy observedMask] == NSTableColumnNoResizing,
                    "legacy NO dynamically sets a zero resizing mask");
    [legacy release];

    for (int resizable = 0; resizable <= 1; ++resizable) {
        LegacyColumnCoder *coder = [[LegacyColumnCoder alloc]
                initWithLegacyResizable: resizable];
        NSTableColumn *decoded = [[NSTableColumn alloc] initWithCoder: coder];
        NSUInteger expected = resizable ? both : NSTableColumnNoResizing;
        failed |= checkCondition([decoded resizingMask] == expected,
                        "legacy keyed BOOL decodes to the documented mask");
        [decoded release];
        [coder release];
    }

    if (!failed)
        puts("PASS: NSTableColumn resizing-mask contract");
    return failed;
}
