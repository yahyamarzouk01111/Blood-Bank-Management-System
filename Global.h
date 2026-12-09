#pragma once
#include <iostream>
#include "clsDonor.h"
#include "clsRecipient.h"

clsDonor CurrentDonor = clsDonor::Find("", "");
clsRecipient CurrentRecipient = clsRecipient::Find("", "");