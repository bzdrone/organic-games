# Organic Games — agent instructions

Read README.md first. This repository is **mostly an archive**: it
restores the author's old Organic Games site (2000–2005) as a record of
the author's history and skills. It is not a revival.

## Scope

- Present the site on its own terms; don't bring in other projects or
  refer to them here.
- Keep it small: restore and explain; don't extend the games or the site,
  modernise the pages, or add new features.

## Archival with light cleanup

- **Default: keep the original.** Restore pages as archived — text,
  layout, links, even dated opinions and rough spots.
- **Cleanups are the author's choice, and few.** The author may tidy a
  handful of embarrassing things. Only make an edit the author has asked
  for or approved; never "improve" pages on your own initiative.
- **Every edit is disclosed** in `CHANGES.md` (page, change, reason) and
  in the commit message. Redacting personal details (others' email
  addresses) counts as an edit and is listed too.
- Keep edits minimal: change or remove the specific text, don't rewrite
  around it.
- **Spelling and typos stay as written** (author's decision). They are
  part of the period record; don't correct them.
- **Rewording is allowed where text crosses a line**, e.g. labelling or
  stereotyping people. Keep the period voice and the author's point (a
  dated opinion or fan phrasing can stay); change only the offending
  words, with the author's approval. Log it as "Reworded one phrase —
  author's edit".
- **Describe cleanups neutrally** in `CHANGES.md`: never quote the
  removed text (e.g. "Removed one sentence — author's edit"). The original
  stays in the private layer.

## External links

- **Old outside links are disabled** by appending `.invalid` to the host
  name (`http://www.flipcode.com.invalid/`). `.invalid` is reserved and
  never resolves, so a click can't reach whoever owns the domain now; the
  original address stays readable. Link text is unchanged.
- Applies to every `http`, `https` and `ftp` link from the original
  pages. Not to `mailto:` or `news:` links.
- **Plain-text addresses** (not clickable) follow the same rule, except
  the author's own old addresses, Amit's page and XML namespaces.
- **Exception:** links deliberately added or kept after checking that
  they still lead to the same resource today (a live domain is not
  enough: parked, redirected or reused domains don't qualify). Currently
  the COMPUTE! review and Wikipedia in `game1.html`, and a few active
  sites on `gameco.html` and `misc.html`. Record each exception in
  `CHANGES.md`.

## Source code

- Source lives under `src/` as ordinary files, the latest version of each
  program only; no zip files, no version history of releases.
- Not included: compiled programs, class files, build and IDE state,
  version-control files and sprite art (the art is withheld, author's
  choice).
- The redaction rules for pages apply to every file: contributors in
  headers and comments become a first name in brackets (`[Chuck]`),
  their emails, handles, initials and job titles are removed; the author
  appears as "Drone" with the author's email kept; example IP addresses
  are private-range; old links are disabled.
- Authors' public-domain notices stay in the headers: the code was placed
  in the public domain by its authors.
- Pages that pointed to zips link to the matching folder under `src/` on
  the `main` branch of this repository (not a tag or commit, so a history
  rewrite doesn't break them); links to this repository are an exception
  to the `.invalid` rule.
- Every edit is logged in `CHANGES.md` (one row per kind of edit) and the
  per-folder hashes in `SOURCES.md` are kept current.
- **Exception to "don't extend": `tools/`.** At the author's request it holds
  a CMake file (MSYS2, not Visual Studio) and a script that draws replacement
  sprite art, so the game runs. It is kept apart from `src/`, which changes
  only where a build needs it (each change logged). Generated art is labeled
  as code-rendered (see `AI-ASSISTANCE.md`).

## TBD markers

Open questions about a page (publishability, IP, cleanups) are marked in
the page itself until the author decides:

- **Content still on the page:** an HTML comment just before it,
  `<!-- TBD: <what to decide> -->`. It doesn't change how the page looks.
- **Content withheld:** the same comment plus a visible placeholder in
  italics, e.g. `<p><i>[Screenshot withheld pending review]</i></p>`, so
  readers aren't left with text pointing at nothing.
- Markers are neutral and short: say what must be decided, never quote
  withheld text or private details. Each withheld item is also listed in
  `CHANGES.md`.
- Find them all with `grep -rn 'TBD:' site/`. **Before publishing, every
  marker is resolved** — content restored, removed, or the placeholder
  kept deliberately (then drop the `TBD:` comment).

## Public and private

This repository may be published. Private material — Wayback captures,
the author's original files before review, the page triage, working
notes — lives in the private layer: a separate private repository in a
git-ignored folder at the root of this one. Read its AGENTS.md if it
exists. Never force-add anything from it.

## Rules for restored content

- **Only what the author wrote or has the right to publish.** No employer
  material (studio code, headers, SDKs, internal documents), no third-party
  files, no code under another licence unless its licence allows it.
- **Other people's words and details:** contributors' code was placed in
  the public domain under the site's rules; their written post mortems,
  profiles and email addresses were not. Redact email addresses; keep
  others' writing out unless the author decides otherwise.
- **Others' messages and recommendations are kept, anonymized**
  (author's decision). Book lists, quoted emails and newsgroup posts
  stay; their senders are shown by first name only, and emails,
  handles, personal web addresses, employers and newsgroup headers are
  removed. Not covered: post mortems, which are left out site-wide
  with an end-of-page note, and text copied wholesale from published
  documents (copyright), which is removed with a note.
- **People are treated by how public they chose to be** (author's
  decision): contributors most strictly; correspondents (people who
  wrote to the author or to a newsgroup) by first name only; people who
  published public pages — fan sites, tools, libraries, academic pages —
  keep their site names and addresses (with `.invalid`). A real name
  inside an address is replaced with `user-removed`, and so is any
  user or account path segment (`/~name/`, a handle or ID), with no
  exemptions; only the author's own account and site or project names
  may stay. Never leave an address next to an anonymized
  person that would identify them (e.g. their mail domain).
- **Contributors by first name only.** Keep first names; remove surnames.
  Each removal is an edit listed in `CHANGES.md`. The aim is that nothing
  in the archive leads back to a contributor: they did not sign up for
  this revival. Only the author is identifiable.
- **Handles are redacted.** Online handles and nicknames of anyone but the
  author can lead back to the person. A contributor's handle becomes their
  first name in brackets (`[Chris]`); any other handle becomes
  `<i>[handle removed]</i>`. The author's own handle may stay.
- **Contributor pages are placeholders**: the first name and
  "[Contributor details removed unless the contributor authorizes their
  publication]". Restore a page only with that contributor's
  permission.
- **Privacy, not erasure.** Anonymizing protects people's privacy; it
  is not meant to erase their work or credit. When a person asks to be
  named, or for their pages or a working link to be restored, the author
  is happy to do it: restore what they ask for (a working link counts
  as an exception under External links), log it in `CHANGES.md` as
  "restored at the request of the person concerned", and keep their
  request in the private layer. The README states this publicly.
- **Sources without trails.** The public `SOURCES.md` gives each file's
  archive date, whether it was edited, and its hash — no per-page original
  URLs or Wayback links, so tracing back to the original files takes
  work. The README's mention of the old site addresses is the only link
  back. Full provenance lives in the private layer.
- **Dates come from evidence, not git.** Commits use today's date; history
  is shown by Wayback capture dates and original file dates.

## Before pushing

Never push on your own initiative. The author reviews first, and pushes
only on their say-so. No automated hooks: the review is a deliberate
step. Before the author reviews, run these and report each result:

- The author's public-review checklist (kept outside this repository);
  report each section.
- **Scan the whole history, not just the latest files**: every commit's
  files and messages, for anything the rules above say must not appear
  (other people's surnames, handles, emails, personal web addresses,
  names or IDs in address paths, newsgroup headers, redacted text) and
  for private or other-project paths and names. Use the generic patterns
  as well as the private term list.
- If unpushed history holds a leak, rewrite the history to remove it
  (keep the commits; don't just add a fixing commit), then confirm the
  old objects are gone.
- Restored pages keep their original line endings, and each hash in
  `SOURCES.md` matches its file.
- Every `TBD:` marker is resolved.
- `AI-ASSISTANCE.md` is an exact copy of the author's master copy.
