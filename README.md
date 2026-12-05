# Organic Games

**This is an archive.** It preserves *Organic Games*, a small volunteer
game-development project and personal site run from 2000 to about 2005,
first at `home.earthlink.net/~uubp/`, then `64.170.189.22/uubp/` and
`drone.homeip.net/uubp/`. The site is not active, the games are not being
developed further, and this repository is not looking for contributions.

The idea was to build a community of volunteers who would "grow" games
from small, well-defined projects: a Rescue Raiders–like game, built in
phases (a simple single-player game, then multiplayer, then gameplay),
with public-domain code, experience points for contributors, and post
mortems for each project.

## What's here

The pages are restored from the Internet Archive's Wayback Machine and,
where available, the author's own copies of the original files. They are
kept as they were, with a few light edits: tidying a handful of things
the author would rather not republish, and removing personal details
such as other people's email addresses. Every edit is listed in
[CHANGES.md](CHANGES.md).

`src/` holds the source of the last version of each program as ordinary
source files: the game, move server, service server, shared library and one
tool from the author's later code, and the shell, tool and splash from 2000. Parts
of it do not build as they stand (see below). Compiled programs and the original art are not included. The code was placed in
the public domain by its authors; contributors' names in the headers are
shortened as on the pages.

Links on the pages that once pointed to zip files lead to the matching folder under `src/` here;
only the latest version of each program is kept.

`tools/` has an MSYS2 build file and a script (`make_sprites.py`) that draws replacement
sprites for all the objects in the game. The game, with the shared library and move server, builds with them and shows its
menu, and the stand-alone move server builds and listens on its port; the other programs are not built yet. The replacement art is code-rendered: an
AI coding agent wrote the script that draws it (see [AI-ASSISTANCE.md](AI-ASSISTANCE.md)),
and the same agent wrote the XInput controller module. The code is otherwise as archived,
except the logged edits.

Links to outside sites are disabled: `.invalid` is added to each host
name, because the old sites are gone and their domains may now belong to
others. A few links to sites that still exist and still serve the same
thing were left working; they are listed in [CHANGES.md](CHANGES.md). The original addresses are kept for reference, except where they
contained a person's name.

## Privacy, not erasure

Other people's names, handles, email addresses and personal web
addresses are shortened or removed to protect their privacy: the people
who took part, wrote in or ran linked sites did not sign up for this
archive. This is not meant to erase anyone's work or credit. If you
contributed to the project, wrote something quoted here, or ran a site
linked from these pages, and would like your name, your own pages or a
working link restored, contact the maintainer through this repository
(for example by opening an issue) and it will be added back.

AI tools help with this project; see [AI-ASSISTANCE.md](AI-ASSISTANCE.md).

## License

The code and the author's own writing are in the public domain; see [LICENSE](LICENSE).
That does not cover other people's words that the pages quote (messages, mailing-list
and newsgroup posts, shown by first name only), nor third-party material the pages
mention or link to; those stay with their owners.
