with
     constructor_copy_non_const.CCBase2,
     constructor_copy_non_const.CCDerived,
     constructor_copy_non_const.CCMoreDerived,
     constructor_copy_non_const.CCMoreDerived2,
     constructor_copy_non_const.CCMoreMoreDerived2,
     constructor_copy_non_const.CCProtectedDerived,
     constructor_copy_non_const.CCProtectedMoreDerived,
     constructor_copy_non_const.CCProtectedMoreDerived2,
     constructor_copy_non_const.CCProtectedMoreMoreDerived2,

     Checks;


procedure Tester
--
--  The case 'constructor_copy_non_const' of upstream's suite, after its Python test: the copy constructors which
--  '%copyctor' adds to classes whose base copies from a reference which is not constant, or protectedly, and to the
--  classes derived from them, each of which C++ constructs.
--
is
   use constructor_copy_non_const,
       Checks;

   ccb2   : aliased CCBase2                    .Item := CCBase2                    .construct;
   ccd    : aliased CCDerived                  .Item := CCDerived                  .construct;
   ccmd   : aliased CCMoreDerived              .Item := CCMoreDerived              .construct;
   ccmd2  : aliased CCMoreDerived2             .Item := CCMoreDerived2             .construct;
   ccmmd2 : aliased CCMoreMoreDerived2         .Item := CCMoreMoreDerived2         .construct;
   cpd    : aliased CCProtectedDerived         .Item := CCProtectedDerived         .construct;
   cpmd   : aliased CCProtectedMoreDerived     .Item := CCProtectedMoreDerived     .construct;
   cpmd2  : aliased CCProtectedMoreDerived2    .Item := CCProtectedMoreDerived2    .construct;
   cpmmd2 : aliased CCProtectedMoreMoreDerived2.Item := CCProtectedMoreMoreDerived2.construct;

   ccb2_Copy   : aliased CCBase2                    .Item := CCBase2                    .construct (ccb2'unchecked_Access);
   ccd_Copy    : aliased CCDerived                  .Item := CCDerived                  .construct (ccd'unchecked_Access);
   ccmd_Copy   : aliased CCMoreDerived              .Item := CCMoreDerived              .construct (ccmd'unchecked_Access);
   ccmd2_Copy  : aliased CCMoreDerived2             .Item := CCMoreDerived2             .construct (ccmd2'unchecked_Access);
   ccmmd2_Copy : aliased CCMoreMoreDerived2         .Item := CCMoreMoreDerived2         .construct (ccmmd2'unchecked_Access);
   cpd_Copy    : aliased CCProtectedDerived         .Item := CCProtectedDerived         .construct (cpd'unchecked_Access);
   cpmd_Copy   : aliased CCProtectedMoreDerived     .Item := CCProtectedMoreDerived     .construct (cpmd'unchecked_Access);
   cpmd2_Copy  : aliased CCProtectedMoreDerived2    .Item := CCProtectedMoreDerived2    .construct (cpmd2'unchecked_Access);
   cpmmd2_Copy : aliased CCProtectedMoreMoreDerived2.Item := CCProtectedMoreMoreDerived2.construct (cpmmd2'unchecked_Access);
begin
   check (ccb2_Copy'Size = ccb2'Size and cpmmd2_Copy'Size = cpmmd2'Size,     "each class, and its copy");

   finish;
end Tester;
