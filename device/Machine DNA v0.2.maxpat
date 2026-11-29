{
  "patcher": {
    "fileversion": 1,
    "classnamespace": "box",
    "appversion": {
      "major": 9,
      "minor": 0,
      "revision": 9,
      "architecture": "x64",
      "modernui": 1
    },
    "rect": [
      20,
      20,
      1070,
      930
    ],
    "openrect": [
      0,
      0,
      1030,
      169
    ],
    "openinpresentation": 1,
    "devicewidth": 1030,
    "title": "Machine DNA v0.2",
    "boxes": [
      {
        "box": {
          "id": "in",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            240,
            60,
            22
          ],
          "text": "midiin"
        }
      },
      {
        "box": {
          "id": "engine",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            300,
            150,
            22
          ],
          "text": "js dna-max.js"
        }
      },
      {
        "box": {
          "id": "out",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            360,
            60,
            22
          ],
          "text": "midiout"
        }
      },
      {
        "box": {
          "id": "defer",
          "maxclass": "newobj",
          "patching_rect": [
            180,
            300,
            65,
            22
          ],
          "text": "deferlow"
        }
      },
      {
        "box": {
          "id": "adapter",
          "maxclass": "newobj",
          "patching_rect": [
            180,
            360,
            200,
            22
          ],
          "text": "js dna-live-adapter.js"
        }
      },
      {
        "box": {
          "id": "controller",
          "maxclass": "newobj",
          "patching_rect": [
            400,
            300,
            180,
            22
          ],
          "varname": "dna_controller",
          "text": "js dna-controller.js"
        }
      },
      {
        "box": {
          "id": "diagroute",
          "maxclass": "newobj",
          "patching_rect": [
            200,
            420,
            80,
            22
          ],
          "text": "route set"
        }
      },
      {
        "box": {
          "id": "diagpre",
          "maxclass": "newobj",
          "patching_rect": [
            200,
            450,
            110,
            22
          ],
          "text": "prepend diag"
        }
      },
      {
        "box": {
          "id": "web",
          "maxclass": "jweb",
          "patching_rect": [
            12,
            12,
            1030,
            169
          ],
          "varname": "dna_compact",
          "presentation": 1,
          "presentation_rect": [
            0,
            0,
            1030,
            169
          ],
          "rendermode": 0,
          "numinlets": 1,
          "numoutlets": 1
        }
      },
      {
        "box": {
          "id": "editor",
          "maxclass": "newobj",
          "patching_rect": [
            700,
            300,
            200,
            22
          ],
          "patcher": {
            "fileversion": 1,
            "classnamespace": "box",
            "rect": [
              80,
              80,
              1060,
              520
            ],
            "openinpresentation": 1,
            "boxes": [
              {
                "box": {
                  "id": "subin",
                  "maxclass": "inlet",
                  "patching_rect": [
                    20,
                    560,
                    30,
                    30
                  ]
                }
              },
              {
                "box": {
                  "id": "subout",
                  "maxclass": "outlet",
                  "patching_rect": [
                    100,
                    560,
                    30,
                    30
                  ]
                }
              },
              {
                "box": {
                  "id": "editorweb",
                  "maxclass": "jweb",
                  "patching_rect": [
                    0,
                    0,
                    1060,
                    520
                  ],
                  "presentation": 1,
                  "presentation_rect": [
                    0,
                    0,
                    1060,
                    520
                  ],
                  "rendermode": 0,
                  "numinlets": 1,
                  "numoutlets": 1
                }
              }
            ],
            "lines": [
              {
                "patchline": {
                  "source": [
                    "subin",
                    0
                  ],
                  "destination": [
                    "editorweb",
                    0
                  ]
                }
              },
              {
                "patchline": {
                  "source": [
                    "editorweb",
                    0
                  ],
                  "destination": [
                    "subout",
                    0
                  ]
                }
              }
            ]
          },
          "text": "p Machine-DNA-Editor"
        }
      },
      {
        "box": {
          "id": "open",
          "maxclass": "newobj",
          "patching_rect": [
            700,
            260,
            90,
            22
          ],
          "text": "pcontrol"
        }
      },
      {
        "box": {
          "id": "route",
          "maxclass": "newobj",
          "patching_rect": [
            400,
            390,
            650,
            22
          ],
          "text": "route preset amount memory decay accent drift seed bypass note channel threshold mapping"
        }
      },
      {
        "box": {
          "id": "preset",
          "maxclass": "live.menu",
          "patching_rect": [
            40,
            520,
            150,
            22
          ],
          "varname": "preset",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Voice",
              "parameter_shortname": "Voice",
              "parameter_type": 2,
              "parameter_mmin": 0,
              "parameter_mmax": 6,
              "parameter_initial": [
                0
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 0,
              "parameter_enum": [
                "Kick",
                "Snare",
                "Closed HH",
                "Open HH",
                "Clap",
                "Tom",
                "Perc"
              ]
            }
          }
        }
      },
      {
        "box": {
          "id": "presetpre",
          "maxclass": "newobj",
          "patching_rect": [
            40,
            560,
            160,
            22
          ],
          "text": "prepend state preset"
        }
      },
      {
        "box": {
          "id": "amount",
          "maxclass": "live.numbox",
          "patching_rect": [
            210,
            520,
            150,
            22
          ],
          "varname": "amount",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Depth",
              "parameter_shortname": "Depth",
              "parameter_type": 0,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0.18
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 1,
              "parameter_order": 1
            }
          }
        }
      },
      {
        "box": {
          "id": "amountpre",
          "maxclass": "newobj",
          "patching_rect": [
            210,
            560,
            160,
            22
          ],
          "text": "prepend state amount"
        }
      },
      {
        "box": {
          "id": "memory",
          "maxclass": "live.numbox",
          "patching_rect": [
            380,
            520,
            150,
            22
          ],
          "varname": "memory",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Memory ms",
              "parameter_shortname": "Memory ms",
              "parameter_type": 0,
              "parameter_mmin": 20,
              "parameter_mmax": 1000,
              "parameter_initial": [
                380
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 2
            }
          }
        }
      },
      {
        "box": {
          "id": "memorypre",
          "maxclass": "newobj",
          "patching_rect": [
            380,
            560,
            160,
            22
          ],
          "text": "prepend state memory"
        }
      },
      {
        "box": {
          "id": "decay",
          "maxclass": "live.numbox",
          "patching_rect": [
            550,
            520,
            150,
            22
          ],
          "varname": "decay",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Decay variation",
              "parameter_shortname": "Decay vari",
              "parameter_type": 0,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0.16
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 1,
              "parameter_order": 3
            }
          }
        }
      },
      {
        "box": {
          "id": "decaypre",
          "maxclass": "newobj",
          "patching_rect": [
            550,
            560,
            160,
            22
          ],
          "text": "prepend state decay"
        }
      },
      {
        "box": {
          "id": "accent",
          "maxclass": "live.numbox",
          "patching_rect": [
            720,
            520,
            150,
            22
          ],
          "varname": "accent",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Accent",
              "parameter_shortname": "Accent",
              "parameter_type": 0,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0.08
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 1,
              "parameter_order": 4
            }
          }
        }
      },
      {
        "box": {
          "id": "accentpre",
          "maxclass": "newobj",
          "patching_rect": [
            720,
            560,
            160,
            22
          ],
          "text": "prepend state accent"
        }
      },
      {
        "box": {
          "id": "drift",
          "maxclass": "live.numbox",
          "patching_rect": [
            890,
            520,
            150,
            22
          ],
          "varname": "drift",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Drift",
              "parameter_shortname": "Drift",
              "parameter_type": 0,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0.05
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 1,
              "parameter_order": 5
            }
          }
        }
      },
      {
        "box": {
          "id": "driftpre",
          "maxclass": "newobj",
          "patching_rect": [
            890,
            560,
            160,
            22
          ],
          "text": "prepend state drift"
        }
      },
      {
        "box": {
          "id": "seed",
          "maxclass": "live.numbox",
          "patching_rect": [
            40,
            700,
            150,
            22
          ],
          "varname": "seed",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Seed",
              "parameter_shortname": "Seed",
              "parameter_type": 0,
              "parameter_mmin": 1,
              "parameter_mmax": 16777215,
              "parameter_initial": [
                4287
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 6
            }
          }
        }
      },
      {
        "box": {
          "id": "seedpre",
          "maxclass": "newobj",
          "patching_rect": [
            40,
            740,
            160,
            22
          ],
          "text": "prepend state seed"
        }
      },
      {
        "box": {
          "id": "bypass",
          "maxclass": "live.numbox",
          "patching_rect": [
            210,
            700,
            150,
            22
          ],
          "varname": "bypass",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Bypass",
              "parameter_shortname": "Bypass",
              "parameter_type": 1,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 7
            }
          }
        }
      },
      {
        "box": {
          "id": "bypasspre",
          "maxclass": "newobj",
          "patching_rect": [
            210,
            740,
            160,
            22
          ],
          "text": "prepend state bypass"
        }
      },
      {
        "box": {
          "id": "note",
          "maxclass": "live.numbox",
          "patching_rect": [
            380,
            700,
            150,
            22
          ],
          "varname": "note",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Target note",
              "parameter_shortname": "Target not",
              "parameter_type": 1,
              "parameter_mmin": -1,
              "parameter_mmax": 127,
              "parameter_initial": [
                36
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 8
            }
          }
        }
      },
      {
        "box": {
          "id": "notepre",
          "maxclass": "newobj",
          "patching_rect": [
            380,
            740,
            160,
            22
          ],
          "text": "prepend state note"
        }
      },
      {
        "box": {
          "id": "channel",
          "maxclass": "live.numbox",
          "patching_rect": [
            550,
            700,
            150,
            22
          ],
          "varname": "channel",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Channel",
              "parameter_shortname": "Channel",
              "parameter_type": 1,
              "parameter_mmin": 0,
              "parameter_mmax": 16,
              "parameter_initial": [
                0
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 9
            }
          }
        }
      },
      {
        "box": {
          "id": "channelpre",
          "maxclass": "newobj",
          "patching_rect": [
            550,
            740,
            160,
            22
          ],
          "text": "prepend state channel"
        }
      },
      {
        "box": {
          "id": "threshold",
          "maxclass": "live.numbox",
          "patching_rect": [
            720,
            700,
            150,
            22
          ],
          "varname": "threshold",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Accent threshold",
              "parameter_shortname": "Accent thr",
              "parameter_type": 1,
              "parameter_mmin": 1,
              "parameter_mmax": 127,
              "parameter_initial": [
                100
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 10
            }
          }
        }
      },
      {
        "box": {
          "id": "thresholdpre",
          "maxclass": "newobj",
          "patching_rect": [
            720,
            740,
            160,
            22
          ],
          "text": "prepend state threshold"
        }
      },
      {
        "box": {
          "id": "mapping",
          "maxclass": "live.numbox",
          "patching_rect": [
            890,
            700,
            150,
            22
          ],
          "varname": "mapping",
          "parameter_enable": 1,
          "saved_attribute_attributes": {
            "valueof": {
              "parameter_longname": "Decay mapping",
              "parameter_shortname": "Decay mapp",
              "parameter_type": 1,
              "parameter_mmin": 0,
              "parameter_mmax": 1,
              "parameter_initial": [
                0
              ],
              "parameter_initial_enable": 1,
              "parameter_unitstyle": 0,
              "parameter_order": 11
            }
          }
        }
      },
      {
        "box": {
          "id": "mappingpre",
          "maxclass": "newobj",
          "patching_rect": [
            890,
            740,
            160,
            22
          ],
          "text": "prepend state mapping"
        }
      },
      {
        "box": {
          "id": "loaded",
          "maxclass": "newobj",
          "patching_rect": [
            20,
            800,
            120,
            22
          ],
          "text": "live.thisdevice"
        }
      },
      {
        "box": {
          "id": "initial",
          "maxclass": "newobj",
          "patching_rect": [
            160,
            800,
            80,
            22
          ],
          "text": "loadbang"
        }
      },
      {
        "box": {
          "id": "initmsg",
          "maxclass": "message",
          "patching_rect": [
            270,
            800,
            60,
            22
          ],
          "text": "init"
        }
      },
      {
        "box": {
          "id": "guide",
          "maxclass": "comment",
          "patching_rect": [
            20,
            860,
            1000,
            40
          ],
          "text": "Machine DNA v0.2 | MIDI engine stays outside jweb. Double-click editor to inspect full UI. Live parameters below retain Set state."
        }
      }
    ],
    "lines": [
      {
        "patchline": {
          "source": [
            "in",
            0
          ],
          "destination": [
            "engine",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "engine",
            0
          ],
          "destination": [
            "out",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "engine",
            1
          ],
          "destination": [
            "defer",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "defer",
            0
          ],
          "destination": [
            "adapter",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            1
          ],
          "destination": [
            "engine",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            4
          ],
          "destination": [
            "adapter",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "adapter",
            0
          ],
          "destination": [
            "diagroute",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "diagroute",
            0
          ],
          "destination": [
            "diagpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "diagpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "web",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            2
          ],
          "destination": [
            "web",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            3
          ],
          "destination": [
            "web",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            2
          ],
          "destination": [
            "editor",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            3
          ],
          "destination": [
            "editor",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "editor",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            5
          ],
          "destination": [
            "open",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "open",
            0
          ],
          "destination": [
            "editor",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "controller",
            0
          ],
          "destination": [
            "route",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            0
          ],
          "destination": [
            "preset",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "preset",
            0
          ],
          "destination": [
            "presetpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "presetpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            1
          ],
          "destination": [
            "amount",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "amount",
            0
          ],
          "destination": [
            "amountpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "amountpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            2
          ],
          "destination": [
            "memory",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "memory",
            0
          ],
          "destination": [
            "memorypre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "memorypre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            3
          ],
          "destination": [
            "decay",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "decay",
            0
          ],
          "destination": [
            "decaypre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "decaypre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            4
          ],
          "destination": [
            "accent",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "accent",
            0
          ],
          "destination": [
            "accentpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "accentpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            5
          ],
          "destination": [
            "drift",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "drift",
            0
          ],
          "destination": [
            "driftpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "driftpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            6
          ],
          "destination": [
            "seed",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "seed",
            0
          ],
          "destination": [
            "seedpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "seedpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            7
          ],
          "destination": [
            "bypass",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "bypass",
            0
          ],
          "destination": [
            "bypasspre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "bypasspre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            8
          ],
          "destination": [
            "note",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "note",
            0
          ],
          "destination": [
            "notepre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "notepre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            9
          ],
          "destination": [
            "channel",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "channel",
            0
          ],
          "destination": [
            "channelpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "channelpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            10
          ],
          "destination": [
            "threshold",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "threshold",
            0
          ],
          "destination": [
            "thresholdpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "thresholdpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "route",
            11
          ],
          "destination": [
            "mapping",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "mapping",
            0
          ],
          "destination": [
            "mappingpre",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "mappingpre",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "initmsg",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "initial",
            0
          ],
          "destination": [
            "initmsg",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "initmsg",
            0
          ],
          "destination": [
            "controller",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "preset",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "amount",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "memory",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "decay",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "accent",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "drift",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "seed",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "bypass",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "note",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "channel",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "threshold",
            0
          ]
        }
      },
      {
        "patchline": {
          "source": [
            "loaded",
            0
          ],
          "destination": [
            "mapping",
            0
          ]
        }
      }
    ],
    "parameters": {
      "preset": [
        "Voice",
        "Voice",
        0
      ],
      "amount": [
        "Depth",
        "Depth",
        0
      ],
      "memory": [
        "Memory ms",
        "Memory ms",
        0
      ],
      "decay": [
        "Decay variation",
        "Decay vari",
        0
      ],
      "accent": [
        "Accent",
        "Accent",
        0
      ],
      "drift": [
        "Drift",
        "Drift",
        0
      ],
      "seed": [
        "Seed",
        "Seed",
        0
      ],
      "bypass": [
        "Bypass",
        "Bypass",
        0
      ],
      "note": [
        "Target note",
        "Target not",
        0
      ],
      "channel": [
        "Channel",
        "Channel",
        0
      ],
      "threshold": [
        "Accent threshold",
        "Accent thr",
        0
      ],
      "mapping": [
        "Decay mapping",
        "Decay mapp",
        0
      ]
    },
    "dependency_cache": [
      {
        "name": "dna-core.js",
        "type": "TEXT",
        "implicit": 1
      },
      {
        "name": "dna-max.js",
        "type": "TEXT",
        "implicit": 1
      },
      {
        "name": "dna-controller.js",
        "type": "TEXT",
        "implicit": 1
      },
      {
        "name": "dna-live-adapter.js",
        "type": "TEXT",
        "implicit": 1
      },
      {
        "name": "ui.html",
        "type": "TEXT",
        "implicit": 1
      }
    ]
  }
}